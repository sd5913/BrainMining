"""Private-use text glyphs drawn from the corresponding mobile HUD SVGs."""
import re

ICONS = {name: chr(0xE900 + index) for index, name in enumerate((
    "hand", "hud_upgrade", "pick", "collection", "guide_flag", "jet", "drill",
    "bomb", "edit", "left", "right", "pause", "back", "sound", "play", "cursor",
))}


def encode_icons(text):
    return re.sub(r"\[\[([a-z_]+)\]\]", lambda match: ICONS[match[1]], text)


def decode_icons(text):
    for name, char in ICONS.items():
        text = text.replace(char, f"[[{name}]]")
    return text
