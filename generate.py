#!/usr/bin/env fontforge
import fontforge

pixel_size = 128
empty_space = True

font = fontforge.font()
font.fontname = "bit8"
font.fullname = "bit8"
font.familyname = "bit8"

for cp in range(256):
    glyph = font.createChar(cp)
    if empty_space and cp == ord(" "):
        glyph.width = pixel_size
        continue
    pen = glyph.glyphPen()
    value = cp
    row = 0
    while row < 8:
        bit = (value >> (7 - row)) & 1
        if not bit:
            row += 1
            continue
        start = row
        while row < 8 and ((value >> (7 - row)) & 1):
            row += 1
        end = row
        y_top = (8 - start) * pixel_size
        y_bottom = (8 - end) * pixel_size
        pen.moveTo((0, y_bottom))
        pen.lineTo((0, y_top))
        pen.lineTo((pixel_size, y_top))
        pen.lineTo((pixel_size, y_bottom))
        pen.closePath()
    glyph.width = pixel_size
    glyph.draw(pen)
    pen = None

font.generate("bit8.ttf")
