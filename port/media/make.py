#!/usr/bin/env python3
"""make.py -- the pictures and films that show the port to people: for the page on GitHub, a post, a trailer

    build/orch/pc run ...  python3 port/media/make.py [NAME...]      in the image wildarms-media (port/docker/Dockerfile.media)
    python3 port/media/index.py FOLDER                               the page that shows them all, from the lists that this writes

NAME picks scenes by the start of their names (scenes.py), "02" those of the second heading; without one, all of them. JOBS=2 runs so many
at a time. Each scene is a script for the scripted player in port/media/ with the options it is played with. The scripts say when a film
begins and ends ("record") and when a picture is taken ("shot"), all with --fast: the same script gives the same film every time, whatever the
machine, and two runs of it that differ in what is only on the screen can be laid side by side.

A film goes from the program through a pipe into ffmpeg, which keeps it without a loss (work/NAME.mkv, small, gone when the scene is done); all that
people see is made from that. Out come, in build/port/media/out/ (never into git, it
is the game's):

    videos/NN-heading/NAME.mp4          1920 x 1080, 60000/1001 pictures a second, with the sound
    videos/NN-heading/NAME-small.mp4    below 10 MB, for a free account on GitHub
    trailer/masters/NN-NAME.mp4         3840 x 2160: a dot of the console's is 9 x 9, nothing is blurred; of what a trailer can use
    pictures/NN-heading/NAME.png        3840 x 2160, the same
    pictures/NN-heading/NAME-1080.png   half of that
    for-you-only/                       the same, of scenes that are not to be published
    lists/NAME.json                     what index.py says of them

LOOK=30 makes only a sheet of every film, work/NAME.jpg, with every thirtieth of its pictures and their numbers: to choose those that become pictures.
"""
import json
import os
import re
import shutil
import subprocess
import sys
import wave
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

from PIL import Image, ImageDraw

sys.path[:0] = ['port/media']
import scenes                                       # noqa: E402
from headings import HEADINGS                       # noqa: E402
from pictures import FONT, enlarged, rows         # noqa: E402

PROGRAM = os.environ.get('PROGRAM', 'build/port/wildarms')
WORK, OUT = Path('build/port/media/work'), Path('build/port/media/out')
LOOK = int(os.environ.get('LOOK', 0))
CARDS = Path('build/port/cards')
RATE = '60000/1001'
SAMPLES = 735.735                                   # a picture
SMALL_MOST = 9.8e6                                  # bytes
# few threads: left alone x264 takes one and a half for each core, all with pictures of their own, and at 3840 x 2160 that is gigabytes
X264 = ('-c:v libx264 -threads 4 -tune animation -pix_fmt yuv420p -colorspace bt709 -color_primaries bt709 -color_trc bt709 -color_range tv -fps_mode cfr -r 60000/1001 '
        '-video_track_timescale 60000 -movflags +faststart').split()
TO_VIDEO = 'scale=out_color_matrix=bt709:out_range=tv:flags=accurate_rnd+full_chroma_inp,format=yuv420p,setsar=1,settb=1001/60000'


SIZES = (1920, 1080, '-preset medium -crf 16'), (3840, 2160, '-preset faster -crf 14 -rc-lookahead 12')


def ffmpeg(*args):
    done = subprocess.run(['ffmpeg', '-hide_banner', '-loglevel', 'error', '-y', *map(str, args)], stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    assert done.returncode == 0, done.stdout.decode()[-2000:]


def heading(name):
    """the folder of a scene: 07-hp-bars for 07/goblins"""
    number = name.split('/')[0]
    return '%s-%s' % (number, HEADINGS[number][0])


# ===== One run of the game =====

def play(title, script, options, card, names, films, env=None):
    """runs a script of port/media/ (or another, by its path); films: what its lines "record" say after $name. Each becomes work/TITLE+film.mkv, without a
    loss, or a sheet of its pictures with LOOK. Gives the log"""
    WORK.mkdir(parents=True, exist_ok=True)
    base = WORK / title
    image = WORK / (title + '.mcd')
    shutil.copy(CARDS / (card + '.mcd'), image)
    pipes = []
    seconds = [film + '-lower' for film in films] if any(o.startswith('--second=') for o in options) else []
    for film in [*films, *seconds]:                 # of the second screen there is one as well
        pipe = Path('%s%s.film%s' % (base, film.removesuffix('-lower'), '.lower' if film in seconds else ''))
        pipe.unlink(missing_ok=True)
        os.mkfifo(pipe)
        out = ['-c:v', 'libx264rgb', '-preset', 'ultrafast', '-qp', '0', '-g', '60', '-threads', '3', '%s%s.mkv' % (base, film)]
        if LOOK:
            out = ['-threads', '1', '-c', 'copy', '-f', 'null', '-',                     # this one reads to the end, whatever the sheet needs
                   '-vf', "drawtext=fontfile=%s:text='%%{n}':fontsize=80:fontcolor=yellow:box=1:boxcolor=black:x=10:y=10,select='not(mod(n,%d))',"
                   'scale=300:-2:flags=area,tile=8x16' % (FONT, LOOK), *'-fps_mode vfr -threads 1 -frames:v 1 -update 1 -q:v 4'.split(), '%s%s.jpg' % (base, film)]
        pipes.append((pipe, subprocess.Popen(['ffmpeg', '-hide_banner', '-loglevel', 'error', '-y', '-framerate', RATE, '-f', 'image2pipe', '-c:v', 'ppm',
                                              '-i', str(pipe), *out], stdout=subprocess.PIPE, stderr=subprocess.STDOUT)))
    script = script if '/' in script else 'port/media/%s.play' % script
    done = subprocess.run(['timeout', '1500', PROGRAM, '--headless', '--fast', '--skip-intro', '--log=sys', '--card1=%s' % image, '--card2=none', *options,
                           '--play=%s,name=%s%s' % (script, base, ''.join(',%s=%s' % pair for pair in names.items()))],
                          stdout=subprocess.PIPE, stderr=subprocess.STDOUT, env={**os.environ, **(env or {})})
    log = done.stdout.decode('latin1')
    Path('%s.log' % base).write_text(log)
    for pipe, encoder in pipes:
        if done.returncode or log.count('record: ') < len(films):
            encoder.kill()                          # it may still wait for the first picture
        said = encoder.communicate()[0].decode()
        pipe.unlink(missing_ok=True)
        assert encoder.returncode in (0, -9), '%s: ffmpeg: %s' % (title, said[-1500:])
    for file in WORK.glob(image.name + '*'):
        file.unlink()
    assert done.returncode == 0, '%s: exit %d: %s' % (title, done.returncode, '\n'.join(re.findall(r'(?:STOP|play:|record).*', log)[-4:]) or log[-600:])
    return log


# ===== Films =====

def shape(w, h):
    """the filter that makes a picture of the film w x h without blurring a dot: enlarged by a whole number, then made smaller if need be, and what is
    beyond the shape cut away"""
    high = -( -h // 240 ) * 240
    fit = '' if high == h else ',scale=-2:%d:flags=area' % h
    return "scale=-2:%d:flags=neighbor%s,crop='min(iw,%d)':%d,pad=%d:%d:(ow-iw)/2:0,%s" % (high, fit, w, h, w, h, TO_VIDEO)


# Both screens, one below the other: a dot of the console's is 4 x 4 of 3840 x 2160 above, and below the 1240 x 1080 of the AYN Thor's as they are
def both_above(w, h):
    by = w / 3840
    return 'scale=-2:%d:flags=area,pad=%d:%d:(ow-iw)/2:%d:0x101014,%s' % (960 * by, w, 1000 * by, 40 * by, TO_VIDEO)


def both_below(w, h):
    by = w / 3840
    return 'scale=-2:%d:flags=area,pad=%d:%d:(ow-iw)/2:%d:0x101014,%s' % (1080 * by, w, 1160 * by, 40 * by, TO_VIDEO)


def ranges(part):
    """(from, to), or more of them: from which picture to which"""
    return [part] if part and isinstance(part[0], int) else list(part or ())


def with_sound(silent, sound, to, part=None, quiet=0.25):
    """the film and its sound, or those parts of it, become one file; the sound does not break off"""
    with wave.open(str(sound)) as w:
        whole, rate = w.getnframes(), w.getframerate()
    parts = [(round(a * SAMPLES), min(whole, round(b * SAMPLES))) for a, b in ranges(part)] or [(0, whole)]
    graph = ''
    for i, (a, b) in enumerate(parts):
        out = quiet if i == len(parts) - 1 else 0.04
        graph += '[1:a]atrim=start_sample=%d:end_sample=%d,asetpts=PTS-STARTPTS,afade=t=in:d=0.04,afade=t=out:st=%.3f:d=%.3f[a%d];' % (a, b, (b - a) / rate - out, out, i)
    graph += ''.join('[a%d]' % i for i in range(len(parts))) + 'concat=n=%d:v=0:a=1[a]' % len(parts)
    ffmpeg('-i', silent, '-i', sound, '-filter_complex', graph, '-map', '0:v', '-map', '[a]', '-c:v', 'copy', '-video_track_timescale', 60000, '-c:a', 'aac', '-b:a', '256k', '-shortest', '-movflags', '+faststart', to)
    silent.unlink()


def length_of(film):
    said = subprocess.run(['ffprobe', '-v', 'error', '-select_streams', 'v', '-count_packets', '-show_entries', 'stream=nb_read_packets,width,height', '-of', 'csv=p=0',
                           str(film)], stdout=subprocess.PIPE).stdout.decode().strip().split(',')
    return int(said[2]), int(said[0]), int(said[1])


def small(film, to):
    """the same below SMALL_MOST: smaller only when it has to be"""
    if film.stat().st_size < SMALL_MOST:
        shutil.copy(film, to)
        return
    pictures = length_of(film)[0]
    log = str(WORK / (to.stem + '-pass'))
    for share in 0.96, 0.85, 0.7:                   # a short film can come out larger than asked for
        if share < 0.96 and to.stat().st_size < SMALL_MOST:
            break
        bits = (SMALL_MOST * share * 8) / (pictures * 1001 / 60000) - 128000
        look = 'null' if bits > 3.2e6 else 'scale=-2:720:flags=area'
        for step in 1, 2:
            ffmpeg('-i', film, '-vf', look, *X264, '-preset', 'medium', '-b:v', int(bits), '-pass', step, '-passlogfile', log,
                   *(['-an', '-f', 'null', '/dev/null'] if step == 1 else ['-c:a', 'aac', '-b:a', '128k', to]))
    for file in WORK.glob(to.stem + '-pass*'):
        file.unlink()


# ===== Pictures =====

def save(im, name):
    """gives the two files"""
    to = OUT / 'pictures' / heading(name) / (name.split('/')[1] + '.png')
    to.parent.mkdir(parents=True, exist_ok=True)
    assert LOOK or im.convert('L').resize((64, 36), Image.BOX).getextrema()[1] > 60, '%s is black' % to
    im.save(to, optimize=True)
    if im.width > 1920:
        im.resize((1920, round(im.height * 1920 / im.width)), Image.BOX).save(to.with_name(to.stem + '-1080.png'), optimize=True)
    return to


# ===== Scenes =====

class Job:
    """what a scene's own function gets: runs of the game, and the films and pictures that come out of them"""

    def __init__(self, scene):
        self.scene, self.name, self.made, self.taken = scene, scene['name'], [], set()

    def title(self, more=''):
        return self.name.replace('/', '-') + more

    def run(self, script=None, options=None, more='', films=('',), card=None, env=None, **names):
        """films: the names after $name in the script's lines "record". Gives the start of the names of the files that the script writes"""
        s = self.scene
        title = self.title(more)
        base = WORK / title
        log = play(title, script or s['play'], (s.get('options', '') if options is None else options).split(), card or s.get('card', scenes.BEST),
                   {**s.get('names', {}), **names}, films, env)
        counts = re.findall(r'record: (\d+) pictures of (\d+) x (\d+), (\d+) samples', log)
        assert len(counts) == len(films), '%s: %d films, not %d' % (title, len(counts), len(films))
        for pictures, _, _, samples in counts:
            assert abs(int(pictures) - int(samples) / SAMPLES) < 1.5, '%s: %s pictures and %s samples' % (title, pictures, samples)
        for f in films if LOOK else ():
            sheet = Image.open('%s%s.jpg' % (base, f)).convert('RGB')
            sheet.crop((0, 0, sheet.width, sheet.convert('L').point(lambda v: 255 * (v > 40)).getbbox()[3])).save('%s%s.jpg' % (base, f), quality=88)
        return base

    def frame(self, base, number):
        """that picture of a film, as the program gave it"""
        to = Path('%s-%d.png' % (base, number))
        if LOOK:
            Image.new('RGB', (1712, 960)).save(to)
        elif to not in self.taken:                      # one of an earlier run may lie there
            self.taken.add(to)
            ffmpeg('-i', '%s.mkv' % base, '-vf', "select='eq(n,%d)'" % number, '-frames:v', 1, to)
        return to

    def film(self, base, name=None, what=None, part=None, **said):
        """the film of a run, or a part of it (from which picture to which): for people, a small one, and one for a trailer"""
        self.cut([base], '[0:v]null[v]', name or self.name, what, part, **said)

    def add_film(self, places, name, what=None, **said):
        to = places[0]
        if len(places) > 1:
            said['master'] = str(places[1].relative_to(OUT))
        small(to, to.with_name(to.stem + '-small.mp4'))
        pictures, w, h = length_of(to)
        ffmpeg('-ss', '%.2f' % (pictures / 59.94 / 2), '-i', to, '-frames:v', 1, '-vf', 'scale=640:-2', to.with_name(to.stem + '-thumb.jpg'))
        self.made.append({'kind': 'film', 'name': name, 'file': str(to.relative_to(OUT)), 'w': w, 'h': h, 'seconds': round(pictures * 1001 / 60000, 1),
                          'what': what or self.scene['what'], **said})

    def picture(self, im, name=None, what=None, **said):
        if LOOK:
            return
        name = name or self.name
        im = enlarged(im) if not isinstance(im, Image.Image) else im
        to = save(im, name)
        im.resize((640, round(im.height * 640 / im.width)), Image.BOX).save(to.with_name(to.stem + '-thumb.jpg'), quality=85)
        self.made.append({'kind': 'picture', 'name': name, 'file': str(to.relative_to(OUT)), 'w': im.width, 'h': im.height, 'what': what or self.scene['what'], **said})


    def compare(self, a, a_said, b, b_said, name, what=None, **said):
        """two moments that are the same one, with words below them; and each alone"""
        if LOOK:
            return
        self.picture(rows([(enlarged(a, None, None, 5), a_said), (enlarged(b, None, None, 5), b_said)]), name, what, **said)
        self.picture(a, name + '-a', a_said, half=1)
        self.picture(b, name + '-b', b_said, half=1)

    def places(self, name, master):
        """where the film for people and the one for a trailer go: without "master" there is only the first"""
        folder = OUT / 'for-you-only' if self.scene.get('private') else OUT
        to = folder / 'videos' / heading(name) / (name.split('/')[1] + '.mp4'), folder / 'trailer/masters' / (name.replace('/', '-') + '.mp4')
        for file in to:
            file.parent.mkdir(parents=True, exist_ok=True)
        return to if master else to[:1]

    def pieces(self, base, *parts):
        """parts of a run (from which picture to which) for join(); the run itself goes away, so that many of them fit on the disk"""
        made = []
        for a, b in () if LOOK else parts:
            for w, h, quality in SIZES:
                ffmpeg('-threads', 2, '-i', '%s.mkv' % base, '-vf', "settb=1001/60000,select='between(n,%d,%d)',setpts=N,%s" % (a, b - 1, shape(w, h)), *X264, *quality.split(),
                       '%s.%d.%d.mp4' % (base, a, h))
            made.append('%s.%d' % (base, a))
        if not LOOK:
            Path('%s.mkv' % base).unlink()
        return made

    def join(self, pieces, sound, name, what=None, master=0, **said):
        """the pieces one after the other, over the sound of one run"""
        if LOOK:
            return
        for (w, h, _), to in zip(SIZES, self.places(name, master)):
            names, silent = WORK / (self.title('-pieces') + '.txt'), WORK / ('%s.%d.mp4' % (self.title('-joined'), h))
            names.write_text(''.join("file '%s'\n" % Path('%s.%d.mp4' % (piece, h)).name for piece in pieces))
            ffmpeg('-f', 'concat', '-safe', 0, '-i', names, '-c', 'copy', silent)
            with_sound(silent, Path('%s.film.wav' % sound), to, (0, length_of(silent)[0]), quiet=1.5)
        self.add_film(self.places(name, master), name, what, **said)

    def cut(self, bases, graph, name, what=None, part=None, sound=0, master=0, shapes=None, **said):
        """a film made of runs that go in step: graph is ffmpeg's, from [0:v], [1:v] .. (each made as large as the film) to [v], with W, H and U for the width, the
        height and a hundredth of the height; part: from which picture to which of all of them, or more such pairs; master: also the one for a trailer; the sound is that of the first, or of the one with this number, or none
        (None); shapes: a function like shape() for each run"""
        if LOOK:
            return
        places = self.places(name, master)
        trim = "select='%s',setpts=N," % '+'.join('between(n,%d,%d)' % (a, b - 1) for a, b in ranges(part)) if part else ''
        for (w, h, quality), to in zip(SIZES, places):
            full = ''.join('[%d:v]%s%s[in%d];' % (i, 'settb=1001/60000,' + trim, (shapes[i] if shapes else shape)(w, h), i) for i in range(len(bases)))
            full += re.sub(r'\b([WHU])\b', lambda m: str({'W': w, 'H': h, 'U': h // 100}[m[0]]), re.sub(r'\[(\d):v\]', r'[in\1]', graph))
            silent = WORK / ('%s.%d.mp4' % (name.replace('/', '-'), h))
            ffmpeg('-filter_complex_threads', 2, *[x for base in bases for x in ('-threads', 2, '-i', '%s.mkv' % base)],
                   '-filter_complex', full + ';[v]format=yuv420p[out]', '-map', '[out]', *X264, *quality.split(), silent)
            wav = Path('%s.film.wav' % bases[sound or 0])
            if sound is None:
                wav = WORK / 'nothing.wav'
                ffmpeg('-f', 'lavfi', '-i', 'anullsrc=r=44100:cl=stereo', '-t', 600, wav)
            with_sound(silent, wav, to, part if sound is not None else None)
        self.add_film(places, name, what, **said)

    def halves(self, bases, words, name, what=None, length=None, **said):
        """two runs beside each other, each with its words below; the one that ends first waits for the other, up to a picture"""
        graph = ''.join("[%d:v]tpad=stop_mode=clone:stop_duration=90,scale=W/2-U:-2:flags=area,pad=W/2:H:(ow-iw)/2:(oh-ih)/2,drawtext=fontfile=%s:text='%s':fontsize=U*3:"
                        "fontcolor=white:x=(w-tw)/2:y=H*0.8[h%d];" % (i, FONT, text.replace(':', '\\:'), i) for i, text in enumerate(words))
        self.cut(bases, graph + '[h0][h1]hstack,trim=end_frame=%d[v]' % length, name, what, **said)

    def touched(self, base):
        """the film of the second screen, with a light spot where a finger is, as phones show it; the same one when nobody touches it"""
        film, spot, marked = Path('%s-lower' % base), WORK / 'spot.png', Path('%s-lower-touched' % base)
        events = [(down == 'down', int(x), int(y), int(n)) for down, x, y, n in
                  re.findall(r'record: finger (\w+) at (-?\d+) (-?\d+) in picture (\d+)', Path('%s.log' % base).read_text())]
        if LOOK or not events:
            return film
        size, stays, at = 130, 10, {}                   # it stays a moment after the finger, or a tap would be too short to see
        for (down, x, y, n), after in zip(events, [*events[1:], (0, 0, 0, events[-1][3] + stays)]):
            at.update((i, (x, y)) for i in range(n, after[3] if down else min(n + stays, after[3])))
        runs = []                                       # from which picture to which it is at one place
        for n, place in sorted(at.items()):
            if runs and runs[-1][1:] == [n - 1, place]:
                runs[-1][1] = n
            else:
                runs.append([n, n, place])
        large = Image.new('RGBA', (size * 4, size * 4))
        draw = ImageDraw.Draw(large)
        draw.ellipse((8, 8, size * 4 - 9, size * 4 - 9), fill=(0, 0, 0, 90))
        draw.ellipse((20, 20, size * 4 - 21, size * 4 - 21), fill=(255, 255, 255, 235))
        draw.ellipse((48, 48, size * 4 - 49, size * 4 - 49), fill=(255, 255, 255, 110))
        large.resize((size, size), Image.LANCZOS).save(spot)
        x, y = ('+'.join('between(n,%d,%d)*%d' % (a, b, place[i] - size // 2) for a, b, place in runs) for i in (0, 1))
        on = '+'.join('between(n,%d,%d)' % (a, b) for a, b, _ in runs)
        ffmpeg('-i', '%s.mkv' % film, '-i', spot, '-filter_complex', "[0:v][1:v]overlay=x='%s':y='%s':enable='%s':format=gbrp,format=gbrp" % (x, y, on),
               '-c:v', 'libx264rgb', '-preset', 'ultrafast', '-qp', 0, '-g', 60, '%s.mkv' % marked)
        return marked

    def both(self, base, name=None, what=None, part=None, **said):
        """both screens of a run, one below the other, a dot of either as so many whole dots of the film's"""
        self.cut([base, self.touched(base)], '[0:v]null[a];[1:v]null[b];[a][b]vstack[v]', name or self.name, what, part, shapes=(both_above, both_below), **said)

    def turns(self, bases, words, seconds, name, what=None, takes=0.5, **said):
        """runs that go in step, one after the other: each for so many seconds, with its words"""
        graph, last, at = '', '[p0]', 0
        for i, text in enumerate(words):
            graph += "[%d:v]drawtext=fontfile=%s:text='%s':fontsize=U*3:fontcolor=white:borderw=U/3:x=U*4:y=H-U*9,trim=start=%.3f:end=%.3f,setpts=PTS-STARTPTS[p%d];" % (
                i, FONT, text.replace(':', '\\:'), at, at + seconds + takes, i)
            if i:
                graph += '%s[p%d]xfade=transition=wiperight:duration=%s:offset=%.3f[q%d];' % (last, i, takes, at, i)
                last = '[q%d]' % i
            at += seconds
        self.cut(bases, graph + last + 'null[v]', name, what, **said)

    def wipe(self, old, new, name, at, takes, what=None, words='Original', **said):
        """begins as the one and becomes the other, in step, at that second"""
        self.cut((old, new), "[0:v]drawtext=fontfile=%s:text='%s':fontsize=U*3:fontcolor=white:x=U*4:y=H-U*8[a];[1:v]trim=start=%s,setpts=PTS-STARTPTS[b];"
                 "[a][b]xfade=transition=wiperight:duration=%s:offset=%s[v]" % (FONT, words, at, takes, at), name, what, sound=1, **said)


def make(scene):
    job = Job(scene)
    scene['make'](job)
    for made in job.made:
        for key in 'options', 'place', 'spoiler', 'private', 'best':
            if key in scene:
                made.setdefault(key, scene[key])
    (OUT / 'lists').mkdir(parents=True, exist_ok=True)
    (OUT / 'lists' / (job.title() + '.json')).write_text(json.dumps(job.made, indent=1))
    for file in WORK.glob(job.title() + '*'):
        if not LOOK and file.suffix in ('.mkv', '.wav', '.png', '.mp4'):
            file.unlink()
    size = sum(f.stat().st_size for f in OUT.rglob('*') if f.is_file())
    print('%s: %s' % (scene['name'], ', '.join('%s %s' % (m['kind'], m.get('seconds', '%dx%d' % (m['w'], m['h']))) for m in job.made)), '(%.1f GB in all)' % (size / 1e9), flush=True)


def main():
    wanted = sys.argv[1:]
    chosen = [s for s in scenes.SCENES if not wanted or any(s['name'].startswith(w) for w in wanted)]
    WORK.mkdir(parents=True, exist_ok=True)
    failed = []

    def one(scene):
        try:
            make(scene)
        except Exception as e:                      # the others go on
            failed.append(scene['name'])
            print('%s: FAILED: %s: %s' % (scene['name'], type(e).__name__, e), flush=True)

    with ThreadPoolExecutor(int(os.environ.get('JOBS', 1))) as pool:
        list(pool.map(one, chosen))
    sys.exit(1 if failed else 0)


if __name__ == '__main__':
    main()
