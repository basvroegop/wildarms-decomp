#!/usr/bin/env python3
"""setup_remove.py [PROGRAM] -- what Setup removes, and above all what it does not (port/setup/installed.c; port/README.md, "Setup")

It makes game folders of its own, with lists as Setup writes them and as somebody who means harm would, and compares every file before and after. Nothing is built and
no disc is needed. PROGRAM: Setup for Linux (default: build/port/setup/linux/holmcross-setup). In a container, as root.
"""
import fcntl
import hashlib
import os
import shutil
import signal
import subprocess
import sys
import time
from pathlib import Path

HERE = Path('/tmp/remove test')
HOME = HERE / 'Spieler 荒野'
GAME = HOME / 'Games/Holmcross'
DATA = HOME / '.local/share/wildarms'
ENTRY = HOME / '.local/share/applications/holmcross.desktop'
DISC = 'Wild Arms (USA).bin'
DISC_BYTES = 637163856
VICTIM = HERE / 'victim.txt'                        # somebody's file, that no list may reach
FILES = {'README.txt': b'read me', 'lib/libSDL2-2.0.so.0': b'SDL', 'licences/SDL2.txt': b'zlib', 'licences/deep/er.txt': b'more'}
OWN = ('setup-files.txt', 'setup-log.txt', 'disc.txt', 'Holmcross.app/Contents/Resources/disc.txt')


def md5(data):
    return hashlib.md5(data).hexdigest()


def tree(folder):
    def what(path):
        if path.is_symlink():
            return 'link to ' + os.readlink(path)
        if path.is_dir():
            return 'folder'
        return '%d bytes' % path.stat().st_size if path.stat().st_size > 1 << 28 else md5(path.read_bytes())
    return {str(path.relative_to(folder)): what(path) for path in sorted(folder.rglob('*'))}


def write_list(lines, end=None):
    text = '# a remark\n' + ''.join('\t'.join(line) + '\n' for line in lines)
    (GAME / 'setup-files.txt').write_bytes(text.encode() + (('end\t%s\n' % md5(text.encode())) if end is None else end).encode())


def lines_of(files, version='0.1.0', disc=False):
    folders = sorted({str(parent) for name in files for parent in Path(name).parents} - {'.'})
    return ([('version', version)] + [('folder', name) for name in folders] + [('file', str(len(data)), md5(data), name) for name, data in files.items()]
            + [('own', name) for name in OWN] + ([('disc', DISC)] if disc else []))


def make(disc=False, version='0.1.0'):
    """a game as Setup leaves it, the player's saves, and somebody else's file beside them"""
    shutil.rmtree(HERE, ignore_errors=True)
    files = dict(FILES, Holmcross=PROGRAM.read_bytes())
    for name, data in files.items():
        (GAME / name).parent.mkdir(parents=True, exist_ok=True)
        (GAME / name).write_bytes(data)
    (GAME / 'Holmcross').chmod(0o755)
    (GAME / 'disc.txt').write_text('# a remark\n/somewhere/%s\n' % DISC)
    (GAME / 'setup-log.txt').write_text('a log')
    if disc:
        with open(GAME / DISC, 'wb') as file:
            file.truncate(DISC_BYTES)
    write_list(lines_of(files, version, disc))
    DATA.mkdir(parents=True)
    (DATA / 'card1.mcd').write_bytes(b'the saves')
    (DATA / 'setup-game.txt').write_text('# a remark\n%s\n' % GAME)
    ENTRY.parent.mkdir()
    ENTRY.write_text('[Desktop Entry]\nName=Holmcross\nExec="%s/Holmcross"\nPath=%s\n' % (GAME, GAME))
    VICTIM.write_bytes(b'of somebody')
    return files


def run(*options, user=0, at=GAME):
    def become():
        if user:
            os.setgid(user)
            os.setuid(user)
    done = subprocess.run([PROGRAM, '--remove=%s' % at, *options], stdout=subprocess.PIPE, stderr=subprocess.STDOUT, env={'HOME': str(HOME)}, preexec_fn=become, timeout=60)
    return done.returncode, done.stdout.decode()


def refuses(words, what, *options, at=GAME):
    before = tree(HERE)
    code, text = run(*options, at=at)
    assert code == 1 and words in text, '%s: it should have said "%s": %d\n%s' % (what, words, code, text)
    assert tree(HERE) == before, '%s: something has changed: %s' % (what, set(tree(HERE).items()) ^ set(before.items()))


def leaves(*expected, options=(), at=GAME):
    """removes, and these files, with the folders that they are in, are all that is left in the game's folder"""
    before = tree(GAME)
    code, text = run(*options, at=at)
    assert code == 0, text
    left = {name for name, kind in (tree(GAME) if GAME.exists() else {}).items() if kind != 'folder'}
    assert left == set(expected), '%s\n%s' % (sorted(left), text)
    assert all(before[name] == kind for name, kind in (tree(GAME) if GAME.exists() else {}).items()), 'something that stayed has changed'
    assert GAME.exists() == bool(expected)
    assert (DATA / 'card1.mcd').read_bytes() == b'the saves' and VICTIM.read_bytes() == b'of somebody'
    assert not (DATA / 'setup-game.txt').exists() and not ENTRY.exists()
    return text


def whole():
    """a game with nothing else in its folder; what is not of this game stays"""
    make()
    text = leaves()
    assert 'The folder is gone' in text and str(DATA) in text and (HOME / 'Games').is_dir(), text
    make()
    ENTRY.write_text('[Desktop Entry]\nPath=%s\n' % (HOME / 'Games/Holmcross 2'))
    (DATA / 'setup-game.txt').write_text('/another/game\n')
    code, text = run()
    assert code == 0 and ENTRY.exists() and (DATA / 'setup-game.txt').exists() and 'application menu' not in text, text


def others():
    """files of the player in the folder, and ours that the player has changed"""
    make()
    (GAME / 'mine.txt').write_text('mine')
    (GAME / 'lib/mine.so').write_text('mine')
    (GAME / 'my mods/a/b').mkdir(parents=True)
    (GAME / 'my mods/a/b/c.txt').write_text('mine')
    (GAME / 'README.txt').write_text('READ me')         # as long as ours
    (GAME / 'licences/deep/er.txt').unlink()
    text = leaves('mine.txt', 'lib/mine.so', 'my mods/a/b/c.txt', 'README.txt')
    assert '4 other files' in text and 'my mods' in text and 'The folder is still there' in text, text
    assert not (GAME / 'licences').exists()
    refuses('There is no list', 'a second time')


def disc():
    """the copy of the disc image stays, goes when the player says so, and is never taken for ours when the list has none"""
    make(disc=True)
    assert 'copy of the disc image is still there' in leaves(DISC)
    make(disc=True)
    leaves(options=['--with-disc-copy'])
    files = make(disc=True)
    write_list(lines_of(files))
    leaves(DISC, options=['--with-disc-copy'])
    make(disc=True)
    (GAME / DISC).write_bytes(b'something else')
    leaves(DISC, options=['--with-disc-copy'])


def links():
    """what a link leads to is not in the folder, even when it is the same to the letter"""
    for name in 'lib', 'licences', 'README.txt', 'licences/SDL2.txt', 'Holmcross', 'disc.txt':
        make()
        away = HERE / 'away'
        shutil.move(GAME / name, away)
        (GAME / name).symlink_to(away)
        before = tree(HERE)
        leaves(name)
        now = tree(HERE)
        assert all(now.get(path) == kind for path, kind in before.items() if path.startswith('away')), name
    make()                                              # the game's folder itself, on another disk: what is in it goes, the link stays
    moved = HERE / 'other disk'
    shutil.move(GAME, moved)
    GAME.symlink_to(moved)
    code, text = run()
    assert code == 0 and GAME.is_symlink() and not tree(moved), text


def no_game():
    """a folder that is called Holmcross, and is something else"""
    make()
    for name in 'setup-files.txt', 'Holmcross':
        (GAME / name).unlink()
        refuses('There is no list', 'without ' + name)
    shutil.rmtree(GAME)
    refuses('There is no list', 'no folder at all')
    refuses('There is no list', 'the folder with all games', at=GAME.parent)
    make()                                              # and a good one, but among the system's own
    system = Path('/usr/share/holmcross-test')
    shutil.rmtree(system, ignore_errors=True)
    shutil.copytree(GAME, system)
    before = tree(system)
    refuses('belongs to the system', 'a system folder', at=system)
    assert tree(system) == before
    shutil.rmtree(system)


def lists():
    """lists that are damaged, or made to reach something else: nothing at all is removed"""
    good = lines_of(make())
    data = VICTIM.read_bytes()
    size, sum = str(len(data)), md5(data)
    paths = ['../../../victim.txt', '../../../../remove test/victim.txt', str(VICTIM), '/' + str(VICTIM), 'lib/../../../../victim.txt', './README.txt', 'lib//x', 'lib/', '/', '', '.',
             '..', 'lib/..', 'lib/.', 'C:/Users/x', 'C:x', '..\\..\\victim.txt', 'lib\\x', 'README.txt:stream', 'README.txt.', 'README.txt ', '~/x*', 'a\x01b', 'x' * 1500]
    for path in paths:
        for line in ('file', size, sum, path), ('link', path), ('folder', path), ('own', path), ('disc', path):
            write_list(good + [line])
            refuses('is damaged', repr(line)[:100])
    for line in [('own', 'mine.txt'), ('own', 'card1.mcd'), ('disc', 'other.bin'), ('disc', '../' + DISC), ('tree', 'lib'), ('file', 'README.txt'), ('file', size, sum, 'a', 'b'),
                 ('file', size), ('version', '1.x'), ('version', ''), ('',), ('end', 'x')]:
        write_list(good + [line])
        refuses('is damaged', repr(line))
    write_list(good[1:])
    refuses('is damaged', 'no version')
    path = GAME / 'setup-files.txt'
    write_list(good)
    whole = path.read_bytes()
    for what, bad in {'half': whole[:len(whole) // 2], 'no end': whole[:whole.rindex(b'end\t')], 'more after it': whole + b'own\tdisc.txt\n', 'a letter': whole.replace(b'lib/', b'lab/', 1),
                      'returns': whole.replace(b'\n', b'\r\n'), 'a zero': whole.replace(b'lib/', b'li\0/', 1), 'empty': b'', 'zeros': bytes(len(whole)), 'only an end': b'end\t%s\n' % md5(b'').encode(),
                      'noise': os.urandom(5000)}.items():
        path.write_bytes(bad)
        refuses('is damaged', what)
    path.unlink()
    (HERE / 'list').write_bytes(whole)
    path.symlink_to(HERE / 'list')
    refuses('is damaged', 'a link')
    path.unlink()
    path.mkdir()
    refuses('is damaged', 'a folder')
    # good to the letter, but what it names is not what is there: it stays, and the rest goes
    make()
    write_list(lines_of(dict(FILES, **{'mine.txt': b'not this'})) + [('folder', 'mine'), ('link', 'mine too')])
    (GAME / 'mine.txt').write_text('mine')
    (GAME / 'mine').write_text('mine')
    (GAME / 'mine too').write_text('mine')
    leaves('mine.txt', 'mine', 'mine too', 'Holmcross')


def running():
    """while the game runs, and while Setup builds in the folder"""
    make()
    script = HERE / 'script'
    script.write_text('until done 60\n')
    files = PROGRAM.parent / 'files'                    # with the letters
    game = subprocess.Popen([GAME / 'Holmcross', '--script=%s' % script, '--from=%s' % (files if files.exists() else PROGRAM.parent)], stdout=subprocess.DEVNULL, env={'HOME': '/tmp/nobody'})
    time.sleep(0.5)
    assert game.poll() is None
    refuses('The game is running', 'it runs')
    game.send_signal(signal.SIGKILL)
    game.wait()
    (GAME / 'setup-work').mkdir()
    (GAME / 'setup-work/log.txt').write_text('a log')
    refuses_nothing = tree(GAME)
    with open(GAME / 'setup-work/setup-lock.txt', 'w') as lock:
        fcntl.flock(lock, fcntl.LOCK_EX)
        code, text = run()
        assert code == 1 and 'building the game in this folder just now' in text and refuses_nothing.items() <= tree(GAME).items(), text
    leaves()                                            # what a Setup has left that failed or was killed
    make()
    (GAME / 'setup-work').mkdir()                       # and a folder that only has its name
    (GAME / 'setup-work/mine.txt').write_text('mine')
    assert 'setup-work' in leaves('setup-work/mine.txt')


def half_way():
    """a folder that cannot be written: it stops, says so, and the next time does the rest"""
    make()
    for path in [HERE, *HERE.rglob('*')]:
        os.chown(path, 1000, 1000)
    (GAME / 'licences').chmod(0o555)
    code, text = run(user=1000)
    assert code == 1 and 'cannot be removed' in text and 'try again' in text, text
    assert (GAME / 'setup-files.txt').exists() and (GAME / 'licences/SDL2.txt').exists() and ENTRY.exists()
    (GAME / 'licences').chmod(0o755)
    code, text = run(user=1000)
    assert code == 0 and not GAME.exists() and not ENTRY.exists(), text


def main():
    for test in whole, others, disc, links, no_game, lists, running, half_way:
        test()
        print('%-10s ok' % test.__name__, flush=True)
    shutil.rmtree(HERE)


if __name__ == '__main__':
    os.chdir(Path(__file__).resolve().parents[2])
    PROGRAM = Path(sys.argv[1] if len(sys.argv) > 1 else 'build/port/setup/linux/holmcross-setup').resolve()
    main()
