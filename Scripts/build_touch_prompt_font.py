"""Build inline HUD glyphs with fonttools and picosvg, then run InstallTouchPromptFont in UE."""
from pathlib import Path
from fontTools.fontBuilder import FontBuilder
from fontTools.pens.cu2quPen import Cu2QuPen
from fontTools.pens.transformPen import TransformPen
from fontTools.pens.ttGlyphPen import TTGlyphPen
from fontTools.svgLib.path import parse_path
from picosvg.svg import SVG
from touch_prompt_icons import ICONS

root = Path(__file__).resolve().parents[1]
glyphs = {".notdef": TTGlyphPen(None).glyph()}
for name in ICONS:
    svg = SVG.parse(root / "Content/UI/Mobile" / (name + ".svg")).topicosvg()
    box = svg.view_box()
    scale = 940 / max(box.w, box.h)
    target = TTGlyphPen(None)
    pen = TransformPen(Cu2QuPen(target, 1, reverse_direction=True),
                       (scale, 0, 0, -scale, 30 - box.x * scale, 840 + box.y * scale))
    for path in svg.shapes():
        parse_path(path.as_path().d, pen)
    glyphs[name] = target.glyph()

font = FontBuilder(1000, isTTF=True)
font.setupGlyphOrder(list(glyphs))
font.setupCharacterMap({ord(char): name for name, char in ICONS.items()})
font.setupGlyf(glyphs)
font.setupHorizontalMetrics({k: (1000, getattr(g, "xMin", 0)) for k, g in glyphs.items()})
font.setupHorizontalHeader(ascent=880, descent=-120)
font.setupNameTable(dict(familyName="BrainMining Touch Icons",styleName="Regular",
                         fullName="BrainMining Touch Icons",psName="BrainMiningTouchIcons"))
font.setupOS2(sTypoAscender=880,sTypoDescender=-120,usWinAscent=880,usWinDescent=120)
font.setupPost()
font.save(root / "SourceAssets/Fonts/BrainMiningTouchIcons.ttf")
