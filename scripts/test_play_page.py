#!/usr/bin/env python3
"""Play the WebAssembly game on the 'Play' page of a built website.

Usage: test_play_page.py <URL of the play page>

The game must show its board, with four pieces in the middle.
After clicking on a square with a dot, there must be a red piece,
which also flips a blue piece. Then, blue does the same.
"""
import sys
import time

import cv2
import numpy
from playwright.sync_api import sync_playwright

TIMEOUT_SECS = 60
N = 8
START = {(3, 3): "R", (4, 4): "R", (4, 3): "B", (3, 4): "B"}


def find_board(shot):
    """Get the left, top and size of the board, None if it is not there.

    The window is green, the empty squares have two shades of grey.
    """
    is_grey = (shot == 32).all(axis=2) | (shot == 64).all(axis=2)
    ys, xs = numpy.nonzero(is_grey)
    if len(xs) < 10000:
        return None
    width, height = xs.max() - xs.min(), ys.max() - ys.min()
    if abs(width - height) > 4:
        return None
    return int(xs.min()), int(ys.min()), int(width)


def get_center(board, x, y):
    left, top, size = board
    return (left + (2 * x + 1) * size // (2 * N),
            top + (2 * y + 1) * size // (2 * N))


def read_pieces(shot):
    """Get the pieces, None if there is no board."""
    board = find_board(shot)
    if board is None:
        return None
    pieces = {}
    for y in range(N):
        for x in range(N):
            # Not in the center, as there may be a dot there
            center_x, center_y = get_center(board, x, y)
            offset = board[2] // (3 * N)
            blue, _, red = shot[center_y - offset, center_x - offset]
            if red > 200:
                pieces[(x, y)] = "R"
            elif blue > 200:
                pieces[(x, y)] = "B"
    return pieces


def main():
    url = sys.argv[1]
    errors = []
    with sync_playwright() as playwright:
        browser = playwright.chromium.launch()
        page = browser.new_page(viewport={"width": 1280, "height": 1200})
        page.on("pageerror", lambda error: errors.append(str(error)))
        page.on("console", lambda m: print(f"console: {m.text}"))
        page.goto(url)
        frame = page.locator("iframe")

        def screenshot():
            data = numpy.frombuffer(frame.screenshot(), numpy.uint8)
            return cv2.imdecode(data, cv2.IMREAD_COLOR)

        def wait_for(what, expected):
            print(f"Waiting for {what}")
            deadline = time.time() + TIMEOUT_SECS
            pieces = read_pieces(screenshot())
            while time.time() < deadline and pieces != expected:
                time.sleep(0.1)
                pieces = read_pieces(screenshot())
            assert pieces == expected, f"No {what}, but {pieces}"

        def click(x, y):
            x, y = get_center(find_board(screenshot()), x, y)
            frame.click(position={"x": x, "y": y})

        wait_for("the start of the game", START)
        assert not errors, errors
        click(0, 0)
        click(5, 3)
        red = {**START, (5, 3): "R", (4, 3): "R"}
        wait_for("the first red piece", red)
        click(5, 2)
        wait_for("the first blue piece", {**red, (5, 2): "B", (4, 3): "B"})
        assert not errors, errors
        browser.close()
    print("OK: the game can be played")


if __name__ == "__main__":
    main()
