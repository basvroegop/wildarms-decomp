#!/usr/bin/env python3
"""setup.py -- the tests of Setup's downloads (port/README.md, "Setup"), and the checksums that they have in them

    port/tests/setup.py pictures            writes port/setup/pictures.txt anew, with the 32-bit program: after a change of what the game shows
    port/tests/setup.py contents            looks through build/port/setup/*.zip and *.tar.gz: nothing of the game, of Sony, of asm/ or of this machine
    port/tests/setup.py build SYSTEM DISC   for linux, in a bare container: builds the game out of the folder build/port/setup/linux, says what it takes, and goes on
                                            with what can go wrong: a folder that cannot be written, a full disk, a stop, a second Setup, an older game, a newer one,
                                            removing it (setup_remove.py)
    port/tests/setup.py cross mac           (or mac-intel) builds its program here, with Linux' compiler and the libraries of that download

port/pk runs them, contents in the image wildarms-setup; for build port/tests/setup.sh makes the container. On Windows and on a Mac the program is
started by hand; port/README.md says how.
"""
import bisect
import hashlib
import io
import os
import re
import shutil
import signal
import subprocess
import sys
import tarfile
import tempfile
import threading
import time
import zipfile
from pathlib import Path

import setup_remove

KEY = os.environ.get('PROGRAM', 'build/port/wildarms')
FILES = 'files'                                     # where parts.txt and the archives are in the downloads for Linux and Windows
PICTURES = Path('port/setup/pictures.txt')
# (options, frames, every how many a picture is in the file). Together 300 pictures. The first has the logos, the film and the title, so the programs of the disc
# before the game; the second a new game, with somebody who walks about and
# gets into a battle.
RUNS = (
    (['--intro', '--frames=3700'], 150),
    (['--skip-intro', '--play=port/setup/trial.play,who=1,seed=2,frames=9000', '--frames=12000'], 150),
)


def said(options):
    result = subprocess.run([KEY, '--headless', '--fast', '--card1=none', '--card2=none', '--settings=none', '--no-mods', '--log=dots'] + options,
                            stdout=subprocess.PIPE, stderr=subprocess.STDOUT, check=True).stdout.decode(errors='replace')
    return re.findall(r'^.*?(frame \d+: picture \d+ x \d+, [0-9a-f]{8})$', result, re.M)


def pictures():
    text = ['# Written by port/tests/setup.py: checksums of pictures that the game shows, for Setup to compare (port/setup/trial.c)']
    for options, wanted in RUNS:
        lines = said(options)
        assert lines == said(options), 'two runs are not the same'
        # those that differ from the one before say most: they come first, spread over the whole run
        new = [line for before, line in zip([''] + lines, lines) if line.split(', ')[-1] != before.split(', ')[-1]]
        assert len(new) >= wanted, '%s: only %d pictures' % (options, len(new))
        chosen = [new[i * (len(new) - 1) // (wanted - 1)] for i in range(wanted)]
        text += ['\t'.join(['play'] + options)] + chosen
        print('%s: %d pictures, %d differ from the one before; %d taken, %s to %s' % (options, len(lines), len(new), wanted, chosen[0], chosen[-1]))
    PICTURES.write_text('\n'.join(text) + '\n')


# ===== what is in the downloads =====

def files_in(name, data):
    """(name, bytes) of every file in an archive, and of those in archives in it"""
    if name.endswith('.zip'):
        with zipfile.ZipFile(io.BytesIO(data)) as archive:
            inner = [(entry.filename, archive.read(entry)) for entry in archive.infolist() if not entry.is_dir()]
    else:
        with tarfile.open(fileobj=io.BytesIO(data)) as archive:
            inner = [(entry.name, archive.extractfile(entry).read() if entry.isfile() else entry.linkname.encode()) for entry in archive if not entry.isdir()]
    for path, content in inner:
        yield name + ':' + path, content
        if re.search(r'\.(zip|tar\.gz|tar\.xz)$', path):
            yield from files_in(name + ':' + path, content)


PIECE = 32                                          # so many bytes the same as in a file of the game are a find


def pieces_of_game():
    """{piece: where it is from}: one out of every sector of the disc, and one out of every 256 bytes of its programs; those with some variety in them"""
    found = {}
    with open('disc/Wild Arms (USA).bin', 'rb') as disc:
        for sector in range(637163856 // 2352):
            piece = disc.read(2352)[1024:1024 + PIECE]
            if len(set(piece)) >= 12:
                found[piece] = 'the disc, sector %d' % sector
    for path in sorted(Path('extracted').iterdir()):
        if path.suffix in ('.EXE', '.08', '.OVR'):
            data = path.read_bytes()
            for at in range(0, len(data) - PIECE, 256):
                if len(set(data[at:at + PIECE])) >= 12:
                    found[data[at:at + PIECE]] = '%s, byte %d' % (path.name, at)
    return found


def lines_of(text):
    """what is written in a C file, without what every header has"""
    return {re.sub(r'\s+', ' ', line).strip() for line in text.splitlines() if len(line.strip()) >= 40 and not line.strip().startswith('#')}


def contents():
    downloads = sorted(path for path in Path('build/port/setup').iterdir() if re.search(r'\.(zip|tar\.gz)$', path.name))
    assert downloads, 'there are no downloads: port/setup/make-setup.sh'
    pieces = pieces_of_game()
    where = list(pieces.values())
    work = Path(tempfile.mkdtemp())
    (work / 'pieces').write_bytes(b''.join(pieces))
    subprocess.run(['gcc', '-O2', '-o', work / 'find', 'port/tests/setup_find.c'], check=True)

    def pieces_in(files):
        """(name, where the piece is from), one for each of the files that has any"""
        said = subprocess.run([work / 'find', work / 'pieces'], input=b''.join(data for _, data in files), stdout=subprocess.PIPE, check=True).stdout.decode()
        found, begins = {}, [0]
        for _, data in files:
            begins.append(begins[-1] + len(data))
        for line in said.splitlines():
            at, number = map(int, line.split())
            found.setdefault(files[bisect.bisect_right(begins, at) - 1][0], where[number])
        return found
    test = [('nothing', bytes(100000)), ('a piece', b'abc' + Path('extracted/WILDARMS.EXE').read_bytes()[300000:302000]), ('more', b'abc')]
    assert list(pieces_in(test)) == ['a piece'], 'the search does not find what is there'
    print('%d pieces of the game to look for' % len(where), flush=True)
    sony = {}
    for path in Path('include/psyq').rglob('*'):
        if path.is_file():
            for line in lines_of(path.read_text(errors='replace')):
                sony.setdefault(line, str(path))
    assert len(sony) > 1000, "Sony's headers are not here (include/psyq/)"
    private = [word for word in (os.environ.get('PRIVATE') or '').split(',') if word]
    finds, seen = [], set()
    for download in downloads:
        count, size, new = 0, 0, []
        for name, data in files_in(download.name, download.read_bytes()):
            count, size = count + 1, size + len(data)
            path = name.split(':')[-1]
            if re.search(r'(^|/)(asm|extracted|disc|build)/|include/psyq/(?!.*README)|\.(bin|cue|chd|mcd|mcr|elf|exe\.elf|png|wav|ixa|ovr|str)$|SCUS|SCPH', path) and not re.search(r'(^|/)(port/include/psyq|tools/zig|tools/wasi)/', path):
                finds.append('%s: such a file does not belong here' % name)
            for word in private:
                if word.encode() in data:
                    finds.append('%s: has "%s" in it' % (name, word))
            key = hashlib.md5(data).digest()
            if key in seen or re.search(r'\.(tar\.xz|zip)$', path):
                continue
            seen.add(key)
            new.append((name, data))
            if re.search(r'\.[ch]$', path) and '/zig/' not in path:
                same = [line for line in lines_of(data.decode(errors='replace')) if line in sony]
                if len(same) > 2:
                    finds.append('%s: %d lines as in %s, such as: %s' % (name, len(same), sony[same[0]], same[0][:80]))
        finds += ['%s: has %d bytes of %s' % (name, PIECE, piece) for name, piece in pieces_in(new).items()]
        print('%s: %d files, %.0f MB' % (download.name, count, size / 1e6), flush=True)
    assert not finds, '\n'.join(finds)
    print('nothing of the game, of Sony or of this machine')


# ===== building with one =====

BUILDER = 'holmcross-setup'
AT = Path('/tmp/setup test/Wïld Ärms 荒野')          # the game's folder: a space, and letters of more than one byte


def tree(folder):
    """{path: checksum} of all there is in a folder"""
    return {str(path.relative_to(folder)): 'folder' if path.is_dir() else hashlib.md5(path.read_bytes()).hexdigest() for path in sorted(Path(folder).rglob('*'))}


def ours():
    """the processes that are not this one and not from before the test"""
    found = []
    for path in Path('/proc').glob('[0-9]*'):
        try:
            command = (path / 'cmdline').read_bytes().replace(b'\0', b' ').decode(errors='replace')
            state = (path / 'stat').read_text().rsplit(')', 1)[1].split()[0]
        except OSError:
            continue
        if state != 'Z' and re.search(r'zig|wasm|holmcross|Holmcross', command) and 'setup.py' not in command:
            found.append(command[:100])
    return found


class Watch(threading.Thread):
    """the most memory that all processes together have had, and the most that lay in a folder's disk"""
    def __init__(self, folder):
        super().__init__(daemon=True)
        self.folder, self.memory, self.disk, self.on = folder, 0, 0, True
        self.before = os.statvfs(folder).f_bfree

    def run(self):
        while self.on:
            now = 0
            for path in Path('/proc').glob('[0-9]*'):
                try:
                    if int(path.name) != os.getpid():
                        now += int(re.search(r'RssAnon:\s+(\d+)', (path / 'status').read_text()).group(1))
                except (OSError, AttributeError):
                    pass
            at = os.statvfs(self.folder)
            self.memory = max(self.memory, now // 1024)
            self.disk = max(self.disk, (self.before - at.f_bfree) * at.f_frsize >> 20)
            time.sleep(0.2)


def start(download, *options, user=0, **more):
    def become():
        if user:
            os.setgid(user)
            os.setuid(user)
    return subprocess.Popen([str(Path(download) / BUILDER)] + list(options), stdout=subprocess.PIPE, stderr=subprocess.STDOUT, preexec_fn=become, env={}, **more)


def setup(download, *options, user=0):
    process = start(download, *options, user=user)
    text = process.communicate(timeout=1500)[0].decode()
    return process.returncode, text


def until(process, words):
    """reads what it prints until there is a line with these words"""
    text = ''
    while words not in text:
        line = process.stdout.readline().decode()
        assert line, 'it ends without "%s":\n%s' % (words, text)
        text += line
    return text


def changed(download, name, change):
    """a copy of the download in which the source has another file"""
    whole = Path(tempfile.mkdtemp()) / 'copy'
    shutil.copytree(download, whole)
    copy = whole / FILES
    with tarfile.open(copy / 'source.tar.xz') as old:
        files = [(entry, old.extractfile(entry).read() if entry.isfile() else None) for entry in old]
    with tarfile.open(copy / 'source.tar.xz', 'w:xz', preset=1, format=tarfile.USTAR_FORMAT) as new:
        for entry, data in files:
            if entry.name.lstrip('./') == name:
                data = change(data)
                entry.size = len(data)
            new.addfile(entry, io.BytesIO(data) if data is not None else None)
    data = (copy / 'source.tar.xz').read_bytes()
    parts = (copy / 'parts.txt').read_text()
    parts = re.sub(r'archive\tsource.tar.xz\t.*', 'archive\tsource.tar.xz\t%d\t%s' % (len(data), hashlib.md5(data).hexdigest()), parts)
    (copy / 'parts.txt').write_text(parts)
    return whole


def relist(game, version=None, more=(), disc=False):
    """changes the list of an installed game, as an older or a newer Setup would have written it"""
    lines = (game / 'setup-files.txt').read_text().split('\n')[:-2]
    if version:
        lines[1] = 'version\t' + version
    for name in more:
        data = (game / name).read_bytes()
        lines.append('file\t%d\t%s\t%s' % (len(data), hashlib.md5(data).hexdigest(), name))
    text = '\n'.join(lines + ['disc\tWild Arms (USA).bin'] * disc) + '\n'
    (game / 'setup-files.txt').write_text(text + 'end\t%s\n' % hashlib.md5(text.encode()).hexdigest())


def build(system, disc, *names):
    download = Path('build/port/setup') / system
    good = '--disc=' + disc
    here = AT.parent
    shutil.rmtree(here, ignore_errors=True)
    here.mkdir(parents=True)
    if os.environ.get('SETUP_BARE'):                # a container that is thrown away: nothing is left that a build could call but Setup's own
        for path in Path('/usr/bin').iterdir():
            path.unlink()
        shutil.rmtree('/usr/sbin', ignore_errors=True)
    done = []

    def test(function):
        if not names or function.__name__ in names or function.__name__ == 'plain':
            function()
            assert not ours(), '%s: these still run: %s' % (function.__name__, ours())
            print('%-10s ok' % function.__name__, flush=True)
            done.append(function.__name__)

    def refuses(words, *options, user=0, at=download, to=here / 'other'):
        code, text = setup(at, '--to=%s' % to, *options, user=user)
        assert code == 1 and words in text, 'it should have said "%s": %d\n%s' % (words, code, text[-1500:])
        assert not (to / 'Holmcross').exists() and not (to / 'setup-new').exists()

    def check():
        """whether the game finds its disc image, and what it says"""
        said = subprocess.run([AT / 'Holmcross', '--headless', '--fast', '--frames=2', '--card1=none', '--card2=none', '--settings=none', '--no-mods'], stdout=subprocess.PIPE, stderr=subprocess.STDOUT, env={'HOME': '/tmp'})
        return said.returncode, said.stdout.decode()

    @test
    def plain():
        watch = Watch(here)
        watch.start()
        begun = time.time()
        code, text = setup(download, good, '--to=%s' % AT)
        watch.on = False
        assert code == 0, text + (AT / 'setup-work/log.txt').read_text()[-3000:]
        print('built in %.0f s; at most %d MB of memory and %d MB on the disk' % (time.time() - begun, watch.memory, watch.disk))
        there = sorted(path.name for path in AT.iterdir())
        assert there == ['Holmcross', 'README.txt', 'add-to-steam.sh', 'disc.txt', 'lib', 'licences', 'modding', 'setup-files.txt', 'setup-log.txt'], there
        assert (AT / 'lib/libSDL2-2.0.so.0').stat().st_size > 1000000 and 'Wïld' not in (AT / 'setup-log.txt').read_text()
        assert (AT / 'disc.txt').read_text().splitlines()[1:] == [disc]
        code, text = check()
        assert code == 0, text
        (AT / 'mine.txt').write_text('of the player')

    before = tree(AT)

    def same():
        assert {name: sum for name, sum in tree(AT).items() if not name.startswith('setup-')} == {name: sum for name, sum in before.items() if not name.startswith('setup-')}

    @test
    def words():
        """whatever can be wrong before it begins"""
        refuses('There is no such file', '--disc=/nowhere/x.bin')
        refuses('This is a folder', '--disc=/tmp')
        small = here / 'game.cue'
        small.write_text('FILE')
        refuses('The large .bin file that belongs to it is not beside it', '--disc=%s' % small)
        small.write_text('FILE "C:\\images\\Track 1.bin" BINARY\r\n  TRACK 01 MODE2/2352\r\n')
        (here / 'Track 1.bin').symlink_to(disc)
        refuses('too little room on the disk', '--disc=%s' % small, to=Path('/small/game'))        # so it has found the image
        small.unlink()
        # whoever is root here may write there, and it does not
        (here / 'way').symlink_to('/usr/lib')
        for folder in ('/usr/share/game', '/', '/etc/x/game', here / 'way/game'):
            refuses('belongs to the system', good, to=Path(folder))
        assert not any(Path(name).exists() for name in ('/usr/share/game', '/etc/x', '/usr/lib/game', '/setup-work'))
        small = here / 'game.chd'
        small.write_text('FILE')
        refuses('another kind of disc image', '--disc=%s' % small)
        refuses('has 4 bytes, so it is another release', '--disc=%s' % small.rename(here / 'x.bin'))
        wrong = here / 'wrong.bin'
        with open(wrong, 'wb') as file:
            file.truncate(637163856)
        refuses('something in it is different', '--disc=%s' % wrong)
        wrong.unlink()
        refuses('the system does not allow it', good, to=Path('/root-only/game'), user=1000)
        refuses('letters too long', good, to=here / '/'.join(['x' * 200] * 5))
        refuses('too little room on the disk', good, to=Path('/small/game'))
        (here / 'mine').mkdir()
        (here / 'mine/README.txt').write_text('of the player')
        refuses('one of them is called "README.txt"', good, to=here / 'mine')
        assert (here / 'mine/README.txt').read_text() == 'of the player'
        (here / 'mine3/Holmcross').mkdir(parents=True)          # a folder with the program's name, as in the folder with all games
        (here / 'mine3/Holmcross/x').write_text('of the player')
        code, text = setup(download, good, '--to=%s' % (here / 'mine3'))
        assert code == 1 and 'one of them is called "Holmcross"' in text and (here / 'mine3/Holmcross/x').read_text() == 'of the player', text
        (here / 'mine2').mkdir()
        (here / 'mine2/x').write_text('of the player')
        refuses('There are other files in the folder where the game would be built', good, '--work=%s' % (here / 'mine2'))
        assert (here / 'mine2/x').read_text() == 'of the player'
        code, text = setup(download, '--what')
        assert code == 2 and 'usage' in text

    @test
    def damaged():
        """a download that did not come whole"""
        whole = Path(tempfile.mkdtemp()) / 'copy'
        shutil.copytree(download, whole)
        copy = whole / FILES
        data = bytearray((copy / 'tools.tar.xz').read_bytes())
        data[len(data) // 2] ^= 1
        (copy / 'tools.tar.xz').write_bytes(data)
        refuses('is damaged', good, at=whole)
        (copy / 'tools.tar.xz').unlink()
        refuses('is missing', good, at=whole)
        (copy / 'parts.txt').unlink()
        refuses('Files of the download are missing', good, at=whole)

    @test
    def stop():
        """Ctrl+C while it builds, over an older game; and a second Setup meanwhile"""
        process = start(download, good, '--to=%s' % AT)
        until(process, ' of 5')
        code, text = setup(download, good, '--to=%s' % AT)
        assert code == 1 and 'building the game in this folder already' in text, text
        assert ours()
        begun = time.time()
        process.send_signal(signal.SIGINT)
        text = process.communicate(timeout=30)[0].decode()
        assert process.returncode == 3 and 'Stopped' in text, text
        print('stopped after %.1f s' % (time.time() - begun))
        same()
        assert {path.name for path in AT.glob('setup-*')} == {'setup-files.txt', 'setup-log.txt'}
        process = start(download, good, '--to=%s' % (here / 'new'))
        until(process, 'Unpacking')
        process.send_signal(signal.SIGTERM)
        process.communicate(timeout=30)
        assert process.returncode == 3 and not (here / 'new').exists()

    @test
    def killed():
        """Setup itself is killed: nothing of it goes on, and the next one begins anew"""
        process = start(download, good, '--to=%s' % AT)
        until(process, ' of 5')
        process.kill()
        process.communicate()
        time.sleep(3)
        assert not ours(), ours()
        same()
        assert (AT / 'setup-work').is_dir()

    @test
    def again():
        """over an older game, in what a killed Setup has left; and with the disc image put into the game's folder now"""
        where = (AT / 'disc.txt').read_text()
        (AT / 'Holmcross').write_text('an older one')
        for name in 'licences/of-before.txt', 'of-before.txt', 'licences/mine.txt':
            (AT / name).write_text('an older one')
        relist(AT, '0.0.9', ['licences/of-before.txt', 'of-before.txt'])        # those two are ours, and the newer game has them no more
        code, text = setup(download, good, '--to=%s' % AT, '--copy-disc')
        assert code == 0, text
        disc = AT / 'Wild Arms (USA).bin'
        assert disc.stat().st_size == 637163856
        assert not (AT / 'disc.txt').exists()                   # which named the other place
        disc.unlink()
        (AT / 'disc.txt').write_text(where)
        assert (AT / 'licences/mine.txt').read_text() == 'an older one'
        (AT / 'licences/mine.txt').unlink()
        same()
        listed = (AT / 'setup-files.txt').read_text()
        assert '\ndisc\t' in listed and 'version\t0.0.9' not in listed and 'of-before' not in listed, listed

    @test
    def version():
        """a newer game is not replaced unasked, nor one that runs, nor somebody's file where the copy of the image would go"""
        listed = (AT / 'setup-files.txt').read_text()
        relist(AT, '0.10')
        code, text = setup(download, good, '--to=%s' % AT)
        assert code == 1 and 'is newer (0.10) than what this Setup builds' in text, text
        (AT / 'setup-files.txt').write_text(listed)
        game = subprocess.Popen([AT / 'Holmcross', '--headless', '--frames=100000', '--card1=none', '--card2=none', '--settings=none', '--no-mods'], stdout=subprocess.DEVNULL,
                                stderr=subprocess.DEVNULL, env={'HOME': '/tmp', 'WILDARMS_DISC': disc})
        time.sleep(1)
        for option in ['--to=%s' % AT, good], ['--remove=%s' % AT]:
            code, text = setup(download, *option)
            assert game.poll() is None and code == 1 and 'is running' in text, text
        game.kill()
        game.wait()
        (AT / 'Wild Arms (USA).bin').write_text('mine')
        code, text = setup(download, good, '--to=%s' % AT, '--copy-disc')
        assert code == 1 and 'there is another one already' in text and (AT / 'Wild Arms (USA).bin').read_text() == 'mine', text
        (AT / 'Wild Arms (USA).bin').unlink()
        same()

    @test
    def place():
        """the game reads the disc image from where it lies, and says what to do when it is there no more"""
        kept = (AT / 'disc.txt').read_text()
        moved = here / 'Gone 荒野.bin'
        (AT / 'disc.txt').write_text(kept.replace(disc, str(moved)))
        code, text = check()
        assert code != 0 and 'The disc image is not where it was' in text and str(moved) in text and 'Setup once more' in text, text
        print('    ' + text.strip().replace('\n', '\n    '))
        moved.symlink_to(disc)
        code, text = check()
        assert code == 0, text
        (AT / 'disc.txt').write_text(kept)

    @test
    def window():
        """the pages of the window, drawn into memory (port/setup/rehearse.c): a wrong file, a folder chosen in the list, a stop, a building, and another"""
        home = here / 'home'
        shutil.rmtree(home, ignore_errors=True)
        (home / 'Downloads/a/b/c').mkdir(parents=True)
        (home / 'Games/old').mkdir(parents=True)
        (home / 'Downloads/a/b/c/Wild Arms (USA).bin').symlink_to(disc)        # what is found is no link: so not this one
        shots = os.environ.get('SHOTS')

        def run(script, *options, **more):
            path = here / 'script.txt'
            path.write_text('\n'.join(line for line in script.split('\n') if shots or not line.strip().startswith('shot')).replace('SHOTS', str(shots)).replace('    ', ''))
            said = subprocess.run([download / BUILDER, '--script=%s' % path, *options], stdout=subprocess.PIPE, stderr=subprocess.STDOUT, env=dict(more, HOME=str(home)), timeout=600)
            assert said.returncode == 0, said.stdout.decode()
            return said.stdout.decode()

        game = home / 'Games/Holmcross'
        run("""
            until looking 0
            shot SHOTS/1-looking.ppm
            press accept
            until browse 0
            press back
            until looking 0
            drop /etc/passwd
            until message 0
            shot SHOTS/2-wrong-file.ppm
            press accept
            drop %s
            until home 0
            shot SHOTS/3-home.ppm
            press accept
            until work 5
            press back
            press left
            shot SHOTS/4-stop.ppm
            press accept
            until home 20""" % disc)
        assert not game.exists() and (home / 'Games/old').exists()
        text = run("""
            press up
            press up
            press up
            press accept
            until browse 0
            shot SHOTS/5-folder.ppm
            press extra
            until home 0
            press accept
            until work 5
            until done 400
            shot SHOTS/6-done.ppm
            press left
            press accept
            until done 5
            shot SHOTS/7-entry.ppm""", good, '--to=%s' % (home / 'Games/x/Holmcross'))
        assert (game / 'Holmcross').stat().st_size > 1000000 and (game / 'disc.txt').read_text().splitlines()[1] == disc, text
        run("""
            shot SHOTS/8-again.ppm
            press accept
            until failed 30
            shot SHOTS/9-failed.ppm
            press accept
            until home 0""", '--disc=%s' % disc, '--from=%s/files' % changed(download, 'src/main/sys_main.c', lambda data: data + b'\nthis is no C\n'), '--to=%s' % game)
        assert (game / 'Holmcross').stat().st_size > 1000000

        # Setup finds the game by itself, also when it is not where it would be put; and it is updated, or not, or removed
        moved = home / 'Elsewhere/Games'
        moved.parent.mkdir()
        shutil.move(home / 'Games', moved)
        (home / '.local/share/wildarms/setup-game.txt').write_text('# a remark\n%s\n' % (moved / 'Holmcross'))
        game = moved / 'Holmcross'
        (game / 'my own file.txt').write_text('mine')
        with open(game / 'Wild Arms (USA).bin', 'wb') as file:
            file.truncate(637163856)
        relist(game, '0.0.9', disc=True)
        run('''
            shot SHOTS/10-update.ppm
            press left
            press left
            press accept
            until remove 0
            shot SHOTS/11-remove.ppm
            press back
            until home 0''', good)
        relist(game, '9.0')
        run('''
            press accept
            until question 0
            shot SHOTS/12-newer.ppm
            press accept
            until home 0
            press accept
            until question 0
            press left
            press accept
            until work 5
            press back
            press left
            press accept
            until home 20''', good)
        before = tree(home)
        run('''
            press left
            press left
            press accept
            until remove 0
            press accept
            until home 0
            press left
            press left
            press accept
            until remove 0
            press up
            press accept
            shot SHOTS/13-with-disc.ppm
            press down
            press accept
            until home 0''', good)
        assert tree(home) == before
        run('''
            press left
            press left
            press accept
            until remove 0
            press left
            press accept
            until removed 5
            shot SHOTS/14-removed.ppm
            press back
            until home 0''', good)
        assert {name for name, kind in tree(game).items() if kind != 'folder'} == {'my own file.txt', 'Wild Arms (USA).bin'}, tree(game)
        assert not (home / '.local/share/wildarms/setup-game.txt').exists()
        # where the system asks before a program may look into the downloads, Setup does not look by itself
        (game / 'Wild Arms (USA).bin').unlink()
        run('''
            wait 1
            shot SHOTS/15-as-on-a-mac.ppm
            press accept
            wait 1
            shot SHOTS/16-not-found.ppm
            press accept
            until browse 0''', SETUP_LIKE_MAC='1')

    @test
    def remove():
        """setup_remove.py, with this very program; and a game that was really built"""
        setup_remove.PROGRAM = (download / BUILDER).resolve()
        setup_remove.main()
        whole = here / 'to be removed'
        shutil.copytree(AT, whole, symlinks=True)
        (whole / 'mine.txt').unlink()
        code, text = setup(download, '--remove=%s' % whole)
        assert code == 0 and not whole.exists(), text

    @test
    def full():
        """the disk becomes full while it builds"""
        def fill():
            until(process, ' of 5')
            try:
                with open('/larger/filler', 'wb') as file:
                    while True:
                        file.write(bytes(1 << 20))
            except OSError:
                pass
        refuses('no program start in this folder', good, to=Path('/larger-files/game'))
        process = start(download, good, '--to=/larger/game')
        fill()
        text = process.communicate(timeout=300)[0].decode()
        assert process.returncode == 1 and 'The disk is full' in text, text
        print('    ' + text.strip().replace('\n', '\n    '))
        os.unlink('/larger/filler')

    @test
    def picture():
        """a game that shows something else"""
        def other(data):
            lines = data.decode().split('\n')
            lines[200] = lines[200][:-1] + ('0' if lines[200][-1] != '0' else '1')
            return '\n'.join(lines).encode()
        code, text = setup(changed(download, 'pictures.txt', other), good, '--to=%s' % AT)
        assert code == 1 and 'it looks different after' in text, text
        assert 'it should be "frame' in (AT / 'setup-work/log.txt').read_text() and not (AT / 'setup-work/tools').exists()
        same()

    @test
    def broken():
        """a file of the source that cannot be compiled"""
        code, text = setup(changed(download, 'src/main/btl_turn.c', lambda data: data + b'\nthis is no C\n'), good, '--to=%s' % AT)
        assert code == 1 and 'has failed at "CC main src/main/btl_turn.c"' in text, text
        assert 'btl_turn.c' in (AT / 'setup-work/log.txt').read_text()
        same()

    print('%d tests ok' % len(done))


def cross(system):
    """builds the game for a Mac here: its download with the programs of Linux' in it. So its list and its compiler's libraries are complete"""
    copy = Path(tempfile.mkdtemp())
    download, linux = Path('build/port/setup') / system / 'Holmcross Setup.app/Contents/Resources', Path('build/port/setup/linux')
    programs = re.compile(r'(\./)?tools/(zig/zig|wasmtool|wabt/bin/\w+)$')
    with tarfile.open(linux / FILES / 'tools.tar.xz') as archive:
        ready = {entry.name: archive.extractfile(entry).read() for entry in archive if programs.match(entry.name)}
    with tarfile.open(download / 'tools.tar.xz') as old, tarfile.open(copy / 'tools.tar.xz', 'w:xz', preset=0, format=tarfile.USTAR_FORMAT) as new:
        for entry in old:
            data = ready.get(entry.name) or (old.extractfile(entry).read() if entry.isfile() else None)
            entry.size = len(data) if data is not None else 0
            new.addfile(entry, io.BytesIO(data) if data is not None else None)
    assert len(ready) == 5, sorted(ready)
    shutil.copy(download / 'source.tar.xz', copy)
    shutil.copy(linux / BUILDER, copy)                 # beside parts.txt it is good as well
    parts = [line for line in (download / 'parts.txt').read_text().splitlines() if not line.startswith(('archive', 'finish'))]
    for name in ('tools.tar.xz', 'source.tar.xz'):
        data = (copy / name).read_bytes()
        parts.append('archive\t%s\t%d\t%s' % (name, len(data), hashlib.md5(data).hexdigest()))
    (copy / 'parts.txt').write_text('\n'.join(parts) + '\n')
    game = Path('build/port/setup-game') / system
    shutil.rmtree(game, ignore_errors=True)
    code, text = setup(copy, '--disc=none', '--to=%s' % game)
    assert code == 0, text + (game / 'setup-work/log.txt').read_text()[-3000:]
    print(text.strip().splitlines()[-2])
    program = game / 'Holmcross.app/Contents/MacOS/Holmcross'
    kind = program.read_bytes()[:8]
    assert kind == bytes.fromhex('cffaedfe0c000001' if system == 'mac' else 'cffaedfe07000001'), kind.hex()
    print('%s: %d bytes, %s' % (program, program.stat().st_size, hashlib.md5(program.read_bytes()).hexdigest()))


if __name__ == '__main__':
    os.chdir(Path(__file__).resolve().parents[2])
    if len(sys.argv) < 2 or sys.argv[1] not in ('pictures', 'contents', 'build', 'cross'):
        sys.exit(__doc__)
    globals()[sys.argv[1]](*sys.argv[2:])
