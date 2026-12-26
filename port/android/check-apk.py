#!/usr/bin/env python3
"""check-apk.py -- looks through a package for Android without a device

    port/android/check-apk.py build/android/holmcross.apk        in the image wildarms-apk (port/docker/Dockerfile.apk)

The package's form, manifest and signature; its libraries (arm64, cut at 16 KB, no name wanted that Android 11 does not have for an app); the Java methods that are in C, on both sides;
and the Java code by dex2oat of Android 13 itself, which does on a device what it does here: go through every method and look for what is not there.
"""
import re
import subprocess
import sys
import tempfile
import zipfile
from pathlib import Path

APK = Path(sys.argv[1])
KIT = Path('/opt/apk/kit/lib')
failed = 0


def say(good, what, more=''):
    global failed
    failed += not good
    print('%-5s %s%s' % ('ok' if good else 'WRONG', what, ': ' + more if more else ''))


def run(*command, **more):
    done = subprocess.run([str(c) for c in command], stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, errors='replace', **more)
    return done.returncode, done.stdout


def names(library, wanted):
    """what a library has (wanted: 0) or needs from others (1), without the names that may be missing"""
    found = set()
    for line in run('readelf', '--dyn-syms', '-W', library)[1].splitlines():
        f = line.split()
        if len(f) >= 8 and f[0][:-1].isdigit() and (f[6] == 'UND') == bool(wanted) and f[4] in ('GLOBAL', 'WEAK') and not (wanted and f[4] == 'WEAK'):
            found.add(f[7].split('@')[0])
    return found


def check_form(package, zipped):
    print('== %s, %d bytes' % (APK, APK.stat().st_size))
    badging = run('/opt/apk/aapt2', 'dump', 'badging', APK)[1]
    first = re.search(r"^package: name='(\S+)' versionCode='(\d+)' versionName='(\S*)'", badging, re.M)
    say(bool(first), 'the manifest is read', ' '.join(first.groups()) if first else badging[:300])
    say("minSdkVersion:'30'" in badging and "targetSdkVersion:'35'" in badging, 'from API 30, for API 35')
    asked = re.findall(r"^uses-permission.*", badging, re.M)
    wanted = [] if 'zigtest' in APK.name else ["uses-permission: name='android.permission.INTERNET'"]
    say(asked == wanted, 'asks for %s' % ('the internet and nothing else' if wanted else 'no permission'), ' '.join(asked) if asked != wanted else '')
    say("native-code: 'arm64-v8a'" in badging, 'arm64 only')
    say(bool(re.search(r"^launchable-activity: name='app\.holmcross", badging, re.M)), 'can be started from the list of apps')
    code, text = run('zipalign', '-c', '-v', '4', APK)
    say(code == 0, 'what is not packed lies at borders of 4 bytes', '' if code == 0 else text[-300:])
    say(zipped.testzip() is None, 'every file unpacks: %d' % len(zipped.namelist()))
    code, text = run('apksigner', 'verify', '--verbose', '--min-sdk-version', '30', APK)
    say(code == 0, 'signed', ', '.join(re.findall(r'using (v\S+) scheme[^:]*: true', text)) if code == 0 else text)


def check_library(path, all_paths):
    code, head = run('readelf', '-hlW', path)
    cuts = [int(x, 16) for x in re.findall(r'^\s+LOAD.*(0x[0-9a-f]+)$', head, re.M)]
    say('AArch64' in head and all(c >= 0x4000 for c in cuts), '%s: arm64, cut at %s KB' % (path.name, '/'.join(str(c // 1024) for c in sorted(set(cuts)))))
    if 'INTERP' not in head and 'DYNAMIC' not in head:
        say(True, '    a program that wants no library')
        return
    dynamic = run('readelf', '-dW', path)[1]
    needed = re.findall(r'\(NEEDED\).*\[(.*)\]', dynamic)
    say('(TEXTREL)' not in dynamic, '    its code is never written to')
    has = set()
    for one in needed:
        there = KIT / one if (KIT / one).exists() else next((p for p in all_paths if p.name == one), None)
        say(bool(there), '    needs %s' % one)
        has |= names(there, 0) if there else set()
    missing = names(path, 1) - has
    say(not missing, '    all %d names it needs are there for an app from API 30 on' % len(names(path, 1)), ' '.join(sorted(missing)))


def check_java(dex, paths):
    code, text = run('dexdump', '-l', 'plain', dex)
    say(code == 0, 'dexdump reads the Java code', '%d classes' % text.count('Class descriptor') if code == 0 else text[-300:])
    # SDL2 tells Java its functions by name and form when it is loaded, others are found by the name Java_...
    data = b''.join(p.read_bytes() for p in paths if p.name != 'libzig.so')
    if paths[0].name == 'libzig.so':
        data = Path('port/android/zigtest/piece.c').read_bytes()
    count, wrong, name, owner = 0, [], None, ''
    for line in text.splitlines():
        if m := re.match(r"\s+Class descriptor\s+: 'L(.*);'", line):
            owner = m[1]
        elif m := re.match(r"\s+name\s+: '(.*)'", line):
            name = m[1]
        elif m := re.match(r"\s+type\s+: '(.*)'", line):
            form = m[1]
        elif re.match(r"\s+access\s+:.*\bNATIVE\b", line):
            count += 1
            long_name = ('Java_' + owner.replace('_', '_1').replace('/', '_') + '_' + name).encode()
            if long_name not in data and not (name.encode() + b'\0' in data and form.encode() + b'\0' in data):
                wrong.append(owner + '.' + name + form)
    say(count and not wrong, 'the %d Java methods in C are there in C' % count, ' '.join(wrong))
    if 'zigtest' not in APK.name:                       # the other way round, port/wasm/outside/android.c
        game = text.split("'Lapp/holmcross/Game;'", 1)[-1].split('Class descriptor', 1)[0]
        asked = re.findall(r'Method\( &?app, "(\w+)", "(\S+)" \)', Path('port/wasm/outside/android.c').read_text())
        lost = [name for name, form in asked if not re.search(r"name\s+: '%s'\s+type\s+: '%s'\s+access\s+: 0x\w+ \(PUBLIC" % (name, re.escape(form)), game)]
        say(asked and not lost, 'the %d Java methods that our C calls are there in Java' % len(asked), ' '.join(lost))


def check_verify(dex, folder):
    """Android 13's own look through the code, against its own framework"""
    art, i18n = '/apex/com.android.art/javalib/', '/apex/com.android.i18n/javalib/'
    boot = ':'.join([art + n + '.jar' for n in ('core-oj', 'core-libart', 'okhttp', 'bouncycastle', 'apache-xml')]
                    + ['/system/framework/' + n + '.jar' for n in ('framework', 'framework-graphics', 'ext')] + [i18n + 'core-icu4j.jar', '/apex/com.android.btservices/javalib/framework-bluetooth.jar'])
    libs = ':'.join('/apex/com.android.%s/lib64' % n for n in ('art', 'i18n', 'runtime', 'conscrypt', 'os.statsd')) + ':/apex/com.android.runtime/lib64/bionic:/system/lib64'
    environment = dict(PATH='/usr/bin:/bin', LD_LIBRARY_PATH=libs, ANDROID_ROOT='/system', ANDROID_ART_ROOT='/apex/com.android.art', ANDROID_I18N_ROOT='/apex/com.android.i18n',
                       ANDROID_TZDATA_ROOT='/apex/com.android.tzdata', ANDROID_DATA=str(folder), ANDROID_LOG_TAGS='*:v')
    code, text = run('/apex/com.android.art/bin/dex2oat64', '--runtime-arg', '-Xbootclasspath:' + boot, '--runtime-arg', '-Xbootclasspath-locations:' + boot, '--boot-image=/nonexistent',
                     '--dex-file=%s' % dex, '--oat-file=%s' % (folder / 'out.odex'), '--compiler-filter=verify', '--instruction-set=arm64', '--runtime-arg', '-verbose:verifier', '--runtime-arg', '-Xuse-stderr-logger', env=environment)
    said = [line for line in text.splitlines() if 'linkerconfig' not in line]
    if '-v' in sys.argv:
        print('\n'.join(said))
    seen = sum(bool(re.search(r'VerifyClass took .* class: (app\.holmcross|org\.libsdl)', line)) for line in said)
    bad = sorted({line.split('] ', 1)[-1] for line in said if re.search(r'verification failures? in|Unresolved Ref|rejecting', line, re.I)})
    say(code == 0 and seen and not bad, 'Android 13 has looked through our %d classes' % seen, '' if code == 0 and seen and not bad else '\n      '.join(bad or said[-15:]))


with tempfile.TemporaryDirectory() as temporary, zipfile.ZipFile(APK) as zipped:
    folder = Path(temporary)
    check_form(APK, zipped)
    paths = []
    for name in zipped.namelist():
        if re.fullmatch(r'lib/arm64-v8a/lib\w+\.so', name) or name == 'classes.dex':
            path = folder / Path(name).name
            path.write_bytes(zipped.read(name))
            paths += [path] if path.suffix == '.so' else []
    for path in paths:
        check_library(path, paths)
    check_java(folder / 'classes.dex', paths)
    check_verify(folder / 'classes.dex', folder)
print('all right' if not failed else '%d WRONG' % failed)
sys.exit(bool(failed))
