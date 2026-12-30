# Reversi

Reversi is a clone of the classic board game,
for two players,
and one of [Richèl Bilderbeek's games](https://richelbilderbeek.github.io/games).

![Reversi, version 3.0](screenshots/Reversi_3_0.png)

- [Play it in your browser](play.md)
  or at [itch.io](https://richelbilderbeek.itch.io/reversi)
- [Download the Windows version](https://richelbilderbeek.github.io/reversi/reversi_windows.zip): unzip it and run `reversi.exe`
- [Download the Debian package](https://richelbilderbeek.github.io/reversi/reversi.deb), for Debian 13 and Ubuntu 24.04 or newer:
  see [how to install it](#install-on-debian-and-ubuntu)
- [Build the game](build.md)

## How to play

The goal is to have the most pieces of your color on the board
when the game ends.

Players take turns placing one piece of their color on the board.
Red starts. The dots show where you can place a piece.

A move is only valid if it flanks one or more of
the other player's pieces:
these pieces must lie in a straight line
(horizontally, vertically or diagonally)
between the new piece and another piece of the current player.
All flanked pieces then flip to the current player's color.

If a player cannot make a valid move, he/she must pass.

The game ends when neither player can make a valid move.
The player with the most pieces wins.

## Install on Debian and Ubuntu

Download and install the package:

```bash
wget https://richelbilderbeek.github.io/reversi/reversi.deb
sudo apt install ./reversi.deb
```

Then start Reversi from the menu, or run `reversi`.
To remove it again, run `sudo apt remove reversi`.
