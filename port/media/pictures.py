"""pictures.py -- pictures of the game made larger without blurring a dot, and put beside each other with words"""
from PIL import Image, ImageDraw, ImageFont

FONT = '/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf'


def enlarged(path, w=3840, h=2160, dot=9):
    """a picture of the game (1 to 4 dots for one of the console's), w x h with dot x dot for one of the console's"""
    im = Image.open(path).convert('RGB')
    high = 480 if im.height == 480 and im.width == 640 else 240
    by = im.height / high
    dot = dot if high == 240 else dot / 2
    big = im.resize((round(im.width / by * dot), round(high * dot)), Image.NEAREST)
    if w is None:
        return big
    to = Image.new('RGB', (w, h))
    to.paste(big, ((w - big.width) // 2, (h - big.height) // 2))
    return to


GROUND = 16, 16, 20


def both(above, below, wide=True):
    """the pictures of both screens, one below the other: 3840 x 2160, or only as large as they are"""
    a, b = enlarged(above, None, None, 4), Image.open(below).convert('RGB')
    w, h, gap = max(a.width, b.width), a.height + b.height, 40
    to = Image.new('RGB', (3840, 2160) if wide else (w + 2 * gap, h + 3 * gap), GROUND)
    top = (to.height - h - gap) // 2
    to.paste(a, ((to.width - a.width) // 2, top))
    to.paste(b, ((to.width - b.width) // 2, top + a.height + gap))
    return to


def rows(*lines, gap=24):
    """pictures with their words below them, side by side in lines: (picture, words), ... The words are as large in every picture that comes out of this, once
    that is shown equally wide"""
    wide = max(sum(im.width for im, _ in line) + gap * (len(line) - 1) for line in lines)
    size = wide // 80
    font = ImageFont.truetype(FONT, size)
    deep = [max(im.height for im, _ in line) + 2 * size for line in lines]
    to = Image.new('RGB', (wide, sum(deep)), GROUND)
    draw, y = ImageDraw.Draw(to), 0
    for line, high in zip(lines, deep):
        x = (wide - sum(im.width for im, _ in line) - gap * (len(line) - 1)) // 2
        for im, words in line:
            to.paste(im, (x, y))
            draw.text((x + im.width / 2, y + im.height + size), words, font=font, fill='white', anchor='mm')
            x += im.width + gap
        y += high
    return to
