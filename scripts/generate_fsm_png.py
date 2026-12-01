#!/usr/bin/env python3
"""用 Pillow 生成 Bootstrap 要求提交的三张 FSM PNG 图。"""

from pathlib import Path

from PIL import Image, ImageDraw, ImageFont

ROOT = Path(__file__).resolve().parents[1]
DOCS = ROOT / "docs"
DOCS.mkdir(exist_ok=True)


def load_font(size: int):
    """优先使用 Windows 中文字体，失败时回退到默认字体。"""
    candidates = [
        Path("C:/Windows/Fonts/msyh.ttc"),
        Path("C:/Windows/Fonts/simhei.ttf"),
    ]
    for candidate in candidates:
        if candidate.exists():
            return ImageFont.truetype(str(candidate), size)
    return ImageFont.load_default()


def draw_diagram(
    filename: str,
    title: str,
    states: list[str],
    transitions: list[tuple[str, str, str]],
) -> None:
    """画一个简化的状态图：方框是状态，箭头文字是事件。"""
    width, height = 900, 560
    image = Image.new("RGB", (width, height), "white")
    draw = ImageDraw.Draw(image)
    title_font = load_font(26)
    box_font = load_font(20)
    small_font = load_font(15)

    draw.text((30, 20), title, fill="black", font=title_font)

    positions = {}
    columns = 2
    box_w, box_h = 220, 70
    start_x, start_y = 80, 110
    for index, state in enumerate(states):
        column = index % columns
        row = index // columns
        x = start_x + column * 360
        y = start_y + row * 140
        positions[state] = (x, y)
        draw.rectangle((x, y, x + box_w, y + box_h), outline="black", width=2)
        draw.text((x + 20, y + 22), state, fill="black", font=box_font)

    for source, target, event in transitions:
        if source not in positions or target not in positions:
            continue
        sx, sy = positions[source]
        tx, ty = positions[target]
        start = (sx + box_w / 2, sy + box_h / 2)
        end = (tx + box_w / 2, ty + box_h / 2)
        draw.line((start[0], start[1], end[0], end[1]), fill="blue", width=2)
        mid_x = (start[0] + end[0]) / 2
        mid_y = (start[1] + end[1]) / 2
        draw.text((mid_x, mid_y), event, fill="red", font=small_font)

    image.save(DOCS / filename)


draw_diagram(
    "turnstile-fsm.png",
    "Turnstile FSM",
    ["LOCKED", "UNLOCKED"],
    [
        ("LOCKED", "UNLOCKED", "COIN"),
        ("UNLOCKED", "UNLOCKED", "PUSH"),
        ("UNLOCKED", "LOCKED", "PASS / TIMEOUT"),
    ],
)

draw_diagram(
    "traffic-fsm.png",
    "Traffic Light FSM",
    ["RED", "GREEN", "YELLOW", "ERROR"],
    [
        ("RED", "GREEN", "TIMER_TICK"),
        ("GREEN", "YELLOW", "TIMER_TICK"),
        ("YELLOW", "RED", "TIMER_TICK"),
        ("RED", "ERROR", "FAULT"),
        ("GREEN", "ERROR", "FAULT"),
        ("YELLOW", "ERROR", "FAULT"),
        ("ERROR", "RED", "RESET"),
    ],
)

draw_diagram(
    "led-fsm.png",
    "LED Controller FSM",
    ["OFF", "BLINK_SLOW", "BLINK_FAST", "ON"],
    [
        ("OFF", "BLINK_SLOW", "SWITCH_TOGGLE"),
        ("BLINK_SLOW", "BLINK_FAST", "SWITCH_TOGGLE"),
        ("BLINK_FAST", "ON", "SWITCH_TOGGLE"),
        ("ON", "OFF", "SWITCH_TOGGLE"),
    ],
)

print("generated docs/turnstile-fsm.png, docs/traffic-fsm.png, docs/led-fsm.png")
