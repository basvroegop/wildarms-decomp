#!/usr/bin/env python3
"""kit.py -- what zig needs to compile for Android: the headers and the names of the functions of its C library

    kit.py BIONIC API OUT [MORE]

BIONIC is a checkout of Android's C library (android.googlesource.com/platform/bionic, open source: BSD and the like). OUT gets include/, lib/ and libc.txt, and
then "zig cc -target aarch64-linux-android.API" works with ZIG_LIBC=OUT/libc.txt. Google's NDK has the same, made of the same files, but wants its terms accepted.

A library is linked against the names in it only. So lib/libc.so, libm.so and libdl.so are made of the lists that bionic has of them (*.map.txt), with nothing in
the functions; the real ones are on the device.

MORE has the same of other parts of Android, for SDL2: include/ and maps/lib*.map.txt (port/android/fetch.sh).
"""
import re
import shutil
import subprocess
import sys
from pathlib import Path

bionic, api, out = Path(sys.argv[1]), int(sys.argv[2]), Path(sys.argv[3])
TARGET = 'aarch64-linux-android.%d' % api
NOT_FOR_APPS = {'apex', 'llndk', 'systemapi', 'platform-only', 'arm', 'x86', 'x86_64', 'riscv64', 'lp32'}


def since(tags):
    """from which level on, and whether for us at all"""
    level = 1
    for tag in tags:
        name, _, number = tag.partition('=')
        if name in ('introduced', 'introduced-arm64'):
            level = int(number) if number.isdigit() else 34             # a new one under its name: U and later
    ours = not NOT_FOR_APPS & set(tags) or 'arm64' in tags
    return level, ours


def names(text):
    """[(version, the one before it, [(name, whether a variable)])] of a list of bionic's"""
    versions, version, kept = [], None, False
    text = re.sub(r'extern "C\+\+" \{.*?\};', '', text, flags=re.S)
    for line in text.splitlines():
        code, _, comment = line.partition('#')
        code, tags = code.strip(), comment.split()
        if code.endswith('{'):
            version, (level, ours) = code[:-1].strip(), since(tags)
            kept = ours and level <= api and not version.endswith(('_PRIVATE', '_PLATFORM', '_DEPRECATED'))
            found = []
        elif code.startswith('}'):
            if kept:
                versions.append((version, code[1:].strip(' ;'), found))
        elif re.fullmatch(r'\w+;', code) and kept:
            level, ours = since(tags)
            if ours and level <= api:
                found.append((code[:-1], 'var' in tags))
    return versions


def library(name, text):
    versions, code, script = names(text), [], []
    for version, before, found in versions:
        code += ['char %s[16];' % n if is_variable else 'void %s( void ) {}' % n for n, is_variable in found]
        script.append('%s { global: %s };' % (version, ' '.join(n + ';' for n, _ in found)))
    if script:
        script[0] = script[0].replace(' };', ' local: *; };')
    (out / 'work').mkdir(exist_ok=True)
    c, v = out / 'work' / (name + '.c'), out / 'work' / (name + '.txt')
    c.write_text('\n'.join(code) + '\n')
    v.write_text('\n'.join(script) + '\n')
    run('-shared', '-nostdlib', '-fno-builtin', '-w', '-fno-sanitize=all', '-Wl,-soname,%s.so' % name, '-Wl,--version-script=%s' % v, '-o', out / 'lib' / (name + '.so'), c)
    print(name, sum(len(found) for _, _, found in versions), 'names')


def run(*words):
    subprocess.run(['zig', 'cc', '-target', TARGET, *map(str, words)], check=True)


include = out / 'include'
shutil.copytree(bionic / 'libc/include', include, dirs_exist_ok=True)
for folder in ('libc/kernel/uapi', 'libc/kernel/android/uapi', 'libc/kernel/uapi/asm-arm64'):
    shutil.copytree(bionic / folder, include, dirs_exist_ok=True, ignore=shutil.ignore_patterns('asm-*[!c]', 'Android.bp') if folder == 'libc/kernel/uapi' else None)
(out / 'lib').mkdir(exist_ok=True)
(out / 'libc.txt').write_text(''.join('%s=%s\n' % (key, value) for key, value in (
    ('include_dir', include.resolve()), ('sys_include_dir', include.resolve()), ('cc_dir', (out / 'lib').resolve()), ('crt_dir', (out / 'lib').resolve()),
    ('msvc_lib_dir', ''), ('kernel32_lib_dir', ''), ('darwin_sdk_dir', ''))))
for name in ('libc', 'libm', 'libdl'):
    library(name, (bionic / name / (name + '.map.txt')).read_text())
if len(sys.argv) > 4:
    more = Path(sys.argv[4])
    shutil.copytree(more / 'include', include, dirs_exist_ok=True)
    for path in sorted((more / 'maps').glob('*.map.txt')):
        library(path.name.split('.')[0], path.read_text())
here = Path(__file__).parent
for name, define in (('crtbegin_dynamic', '-DPROGRAM'), ('crtbegin_so', '-DLIBRARY')):
    run('-c', '-O2', '-fPIC', '-fno-sanitize=all', define, '-o', out / 'lib' / (name + '.o'), here / 'crt.c')
empty = out / 'work' / 'empty.c'
empty.write_text('')
for name in ('crtend_android', 'crtend_so'):
    run('-c', '-o', out / 'lib' / (name + '.o'), empty)
shutil.rmtree(out / 'work')
