#!/usr/bin/env python3
"""index.py -- the page that shows all that make.py made: heading by heading, the ones to take first

    python3 port/media/index.py FOLDER

FOLDER is build/port/media/out/ or a copy of it. index.html needs nothing but the files beside it: no network, no script. It says of each picture and film
what it shows, with which options and which save it was made and how large its files are. Only Python's own library is needed.
"""
import html
import json
import sys
from pathlib import Path

sys.path[:0] = [str(Path(__file__).parent)]
from headings import HEADINGS                       # noqa: E402

STYLE = """
body { background: #15151a; color: #e8e8ee; font: 16px/1.45 system-ui, sans-serif; margin: 0 auto; max-width: 1500px; padding: 1.5em }
h1, h2 { font-weight: 600 } h2 { border-top: 1px solid #3a3a48; margin-top: 2.2em; padding-top: 1em }
a { color: #9cc4ff } nav a { display: inline-block; margin: 0 1.2em .3em 0 }
.all { display: grid; gap: 1.2em; grid-template-columns: repeat(auto-fill, minmax(420px, 1fr)) }
.one { background: #20202a; border-radius: 8px; overflow: hidden } .one.best { outline: 3px solid #e7b93c }
.one img, .one video { background: #000; display: block; height: auto; max-height: 420px; object-fit: contain; width: 100% }
.one p { margin: .5em .8em } .small { color: #a8a8b8; font-size: 13px; overflow-wrap: anywhere }
.mark { background: #e7b93c; border-radius: 4px; color: #15151a; font-size: 13px; font-weight: 600; padding: 1px 7px } .mark.no { background: #d9573f; color: #fff }
"""


def size(path):
    n = path.stat().st_size
    return '%.1f MB' % (n / 1e6) if n >= 1e5 else '%d kB' % (n / 1e3)


def link(folder, path, words):
    """a link with the size of the file, if it is there"""
    file = folder / path
    return '<a href="%s">%s</a> %s' % (html.escape(path), words, size(file)) if file.exists() else ''


def card(folder, one):
    path = Path(one['file'])
    beside = lambda more: str(path.with_name(path.stem + more))         # noqa: E731
    thumb = html.escape(beside('-thumb.jpg'))
    if one['kind'] == 'film':
        show = '<video controls loop preload="none" poster="%s" src="%s"></video>' % (thumb, html.escape(str(path)))
        files = [link(folder, str(path), '%dx%d' % (one['w'], one['h'])), link(folder, beside('-small.mp4'), 'small'), link(folder, one.get('master', '-'), '4K master')]
    else:
        show = '<a href="%s"><img loading="lazy" src="%s" alt=""></a>' % (html.escape(str(path)), thumb)
        files = [link(folder, str(path), '%dx%d' % (one['w'], one['h'])), link(folder, beside('-1080.png'), '1920 wide')]
    marks = ''.join('<span class="mark%s">%s</span> ' % (style, words) for key, style, words in
                    (('best', '', 'take this one'), ('private', ' no', 'for you only'), ('spoiler', ' no', 'spoiler')) if one.get(key))
    more = [one.get('note', ''), one['spoiler'] if isinstance(one.get('spoiler'), str) else '', 'Place: ' + one['place'] if one.get('place') else '',
            'Options: ' + one['options'] if one.get('options') else '']
    return '<div class="one%s">%s<p>%s%s%s</p><p class="small">%s</p><p class="small">%s</p></div>' % (
        ' best' if one.get('best') else '', show, marks, html.escape(one['what']), ' (%s s)' % one['seconds'] if 'seconds' in one else '',
        ' &middot; '.join(f for f in files if f), '<br>'.join(html.escape(m) for m in more if m))


def main():
    folder = Path(sys.argv[1])
    made = [one for file in sorted((folder / 'lists').glob('*.json')) for one in json.loads(file.read_text())]
    made = [one for one in made if (folder / one['file']).exists()]
    parts, there = [], []
    for number, (short, words) in sorted(HEADINGS.items()):
        mine = [one for one in made if one['name'].split('/')[0] == number]
        if not mine:
            continue
        there.append('<a href="#%s">%s</a>' % (short, html.escape(words)))
        parts.append('<h2 id="%s">%s</h2>' % (short, html.escape(words)))
        for title, kind, half in ('Films', 'film', 0), ('Pictures', 'picture', 0), ('The halves of the comparisons, each alone', 'picture', 1):
            some = sorted((one for one in mine if one['kind'] == kind and one.get('half', 0) == half), key=lambda one: -one.get('best', 0))
            if some:
                parts.append('<h3>%s</h3><div class="all">%s</div>' % (title, ''.join(card(folder, one) for one in some)))
    (folder / 'index.html').write_text('<!doctype html><html lang="en"><meta charset="utf-8"><meta name="viewport" content="width=device-width"><title>Holmcross: pictures '
                                       'and films</title><style>%s</style><h1>Holmcross: pictures and films</h1><nav>%s</nav>%s</html>' % (STYLE, ''.join(there), ''.join(parts)))
    print('%d films and %d pictures' % (sum(one['kind'] == 'film' for one in made), sum(one['kind'] == 'picture' for one in made)))


if __name__ == '__main__':
    main()
