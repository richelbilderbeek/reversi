<!-- markdownlint-disable MD013 --><!-- Tables cannot be split up over lines, hence will break 80 characters per line -->

# Requirements

These are the requirements of Reversi.
The status of a requirement is 'Done' or 'To do'.
Its proof links to the proof that it is done, or to its GitHub issue.

## 1. Requirements

The requirements of these requirements.

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R1.1 | All requirements are kept in `docs/requirements.md`, in a table for each section | Done | [1](https://github.com/richelbilderbeek/reversi/blob/main/reversi_test.cpp#L174) |
| R1.1.1 | A table of requirements has the columns 'ID' (such as `R1.1`), 'Requirement' (its text), 'Status' and 'Proof' | Done | [1](https://github.com/richelbilderbeek/reversi/blob/main/reversi_test.cpp#L182) |
| R1.1.2 | The status of a requirement is 'Done' or 'To do' | Done | [1](https://github.com/richelbilderbeek/reversi/blob/main/reversi_test.cpp#L191) |
| R1.1.3 | The 'Proof' column links to one or more pieces of proof that the requirement is done: a test in the code, a screenshot or a GitHub issue that has been closed with success | Done | [1](https://github.com/richelbilderbeek/reversi/blob/main/reversi_test.cpp#L200) |
| R1.1.4 | The pieces of proof are numbered, e.g. '1, 2, 3' | Done | [1](https://github.com/richelbilderbeek/reversi/blob/main/reversi_test.cpp#L214) |
| R1.1.5 | The proof for a requirement with the 'To do' status always links to a GitHub issue | Done | [1](https://github.com/richelbilderbeek/reversi/blob/main/reversi_test.cpp#L227) |
| R1.2 | Each requirement has a number, `Ra.b`, where `a` is its section and `b` its place in the section (and `Ra.b.c` for a part of a requirement) | Done | [1](https://github.com/richelbilderbeek/reversi/blob/main/reversi_test.cpp#L236) |
| R1.2.1 | Each requirement that is done, and can be tested by code, is tested by one minimal test, of which the documentation says which requirement it tests, such as `/// Tests R1.2: ...` | Done | [1](https://github.com/richelbilderbeek/reversi/blob/main/reversi_test.cpp#L246) |
| R1.3 | The section headings are numbered successively, starting at 1, such as '1. Requirements'. The requirements of a section start with the number of their section, such as `R1.`, and are numbered successively, as are their parts | Done | [1](https://github.com/richelbilderbeek/reversi/blob/main/reversi_test.cpp#L261) |
| R1.4 | When a requirement mentions another section, such as [the screen](#4-screen) or [the website](#8-website), it links to that section | Done | [1](https://github.com/richelbilderbeek/reversi/blob/main/reversi_test.cpp#L286) |

## 2. Game

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R2.1 | Reversi is a clone of the classic board game, for two players | Done | [1](https://github.com/richelbilderbeek/reversi/blob/main/reversi_test.cpp#L312) |
| R2.2 | The goal is to have the most pieces of your color on the board when the game ends | Done | [1](https://github.com/richelbilderbeek/reversi/blob/main/reversi_test.cpp#L318) |
| R2.3 | The game is played by clicking with the mouse | Done | [1](https://github.com/richelbilderbeek/reversi/blob/main/reversi_test.cpp#L324) |
| R2.4 | The goal of the game is to be simple and fun and not too serious | Done | [1](screenshots/Reversi_3_0.png) |

## 3. Rules

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R3.1 | The game starts with four pieces in the middle: two of each color, at opposite corners. Red starts | Done | [1](https://github.com/richelbilderbeek/reversi/blob/main/reversi_test.cpp#L336), [2](screenshots/Reversi_3_0.png) |
| R3.2 | A piece can only be put on an empty square where it flanks one or more pieces of the other player: these are in a straight line (horizontally, vertically or diagonally) between the new piece and another piece of that color | Done | [1](https://github.com/richelbilderbeek/reversi/blob/main/reversi_test.cpp#L344) |
| R3.3 | All flanked pieces get the current player's color | Done | [1](https://github.com/richelbilderbeek/reversi/blob/main/reversi_test.cpp#L361) |
| R3.4 | A player that cannot put a piece must pass. Else, a player cannot pass | Done | [1](https://github.com/richelbilderbeek/reversi/blob/main/reversi_test.cpp#L408) |
| R3.5 | The game ends when neither player can put a piece. The player with the most pieces wins | Done | [1](https://github.com/richelbilderbeek/reversi/blob/main/reversi_test.cpp#L421), [2](screenshots/ReversiEnd_3_0.png) |
| R3.6 | The board can have 4 x 4, 6 x 6, 8 x 8 or 10 x 10 squares | Done | [1](https://github.com/richelbilderbeek/reversi/blob/main/reversi_test.cpp#L448) |
| R3.7 | One can undo all moves of a game | Done | [1](https://github.com/richelbilderbeek/reversi/blob/main/reversi_test.cpp#L466) |

## 4. Screen

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R4.1 | The squares of the players are red and blue, the empty squares are dark | Done | [1](https://github.com/richelbilderbeek/reversi/blob/main/reversi_test.cpp#L507), [2](screenshots/Reversi_3_0.png) |
| R4.2 | Dots in the current player's color show where he/she can put a piece | Done | [1](https://github.com/richelbilderbeek/reversi/blob/main/reversi_test.cpp#L521), [2](screenshots/Reversi_3_0.png) |
| R4.3 | The text above the board shows whose turn it is, if one must pass, the score and, at the end, who has won | Done | [1](https://github.com/richelbilderbeek/reversi/blob/main/reversi_test.cpp#L543), [2](screenshots/Reversi_3_0.png), [3](screenshots/ReversiEnd_3_0.png) |
| R4.4 | The buttons below the board are 'Pass', 'Undo', the size of the board, 'New game' and 'About' | Done | [1](https://github.com/richelbilderbeek/reversi/blob/main/reversi_test.cpp#L570), [2](screenshots/Reversi_3_0.png) |
| R4.5 | The board is square and scales to the size of the window | Done | [1](https://github.com/richelbilderbeek/reversi/blob/main/reversi_test.cpp#L587) |
| R4.6 | 'About' shows the version of the game, its history and its license | Done | [1](https://github.com/richelbilderbeek/reversi/blob/main/reversi_test.cpp#L604), [2](screenshots/ReversiAbout_3_0.png) |

## 5. Technical

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R5.1 | The code is at <https://github.com/richelbilderbeek/reversi> | Done | [1](https://github.com/richelbilderbeek/reversi/blob/main/reversi_test.cpp#L619) |
| R5.2 | Written in C++17 | Done | [1](https://github.com/richelbilderbeek/reversi/blob/main/reversi_test.cpp#L625) |
| R5.3 | The game uses Qt 6 | Done | [1](https://github.com/richelbilderbeek/reversi/blob/main/reversi_test.cpp#L631) |
| R5.4 | The game is free software, with the GPL 3.0 license | Done | [1](https://github.com/richelbilderbeek/reversi/blob/main/reversi_test.cpp#L638) |
| R5.5 | Reversi has a 100% code coverage | Done | [1](https://github.com/richelbilderbeek/reversi/blob/main/reversi_test.cpp#L645) |
| R5.6 | Each requirement that can be tested by code, must be tested by code. Such requirements provide proof by a direct link to the test with which the requirement is tested | Done | [1](https://github.com/richelbilderbeek/reversi/blob/main/reversi_test.cpp#L664) |

## 6. Platforms and release

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R6.1 | The game is cross-platform: it runs on Linux and Windows | Done | [1](https://github.com/richelbilderbeek/reversi/blob/main/reversi_test.cpp#L678) |
| R6.2 | The Windows version can be downloaded and runs without installing Qt | Done | [1](https://github.com/richelbilderbeek/reversi/blob/main/reversi_test.cpp#L685) |
| R6.3 | The game can be played in a web browser | Done | [1](https://github.com/richelbilderbeek/reversi/blob/main/reversi_test.cpp#L692) |
| R6.4 | The game can be played on [itch.io](https://richelbilderbeek.itch.io/reversi) | Done | [1](https://github.com/richelbilderbeek/reversi/blob/main/reversi_test.cpp#L699) |
| R6.5 | Every change to the game is uploaded to itch.io automatically | Done | [1](https://github.com/richelbilderbeek/reversi/blob/main/reversi_test.cpp#L705) |
| R6.6 | The game can be downloaded as a Debian package, for Debian 13 and Ubuntu 24.04 or newer | Done | [1](https://github.com/richelbilderbeek/reversi/blob/main/reversi_test.cpp#L712) |

## 7. Continuous integration

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R7.1 | A CI script checks that the game builds and that its tests pass | Done | [1](https://github.com/richelbilderbeek/reversi/blob/main/reversi_test.cpp#L720) |
| R7.2 | A CI script checks that the code coverage is 100% | Done | [1](https://github.com/richelbilderbeek/reversi/blob/main/reversi_test.cpp#L727) |
| R7.3 | A CI script checks that the desktop versions start and keep running | Done | [1](https://github.com/richelbilderbeek/reversi/blob/main/reversi_test.cpp#L733) |
| R7.4 | A CI script checks that the browser version works, by playing it in a browser | Done | [1](https://github.com/richelbilderbeek/reversi/blob/main/reversi_test.cpp#L739) |
| R7.5 | A CI script checks the style of all Markdown files | Done | [1](https://github.com/richelbilderbeek/reversi/blob/main/reversi_test.cpp#L745) |
| R7.6 | A CI script checks the spelling of all Markdown files | Done | [1](https://github.com/richelbilderbeek/reversi/blob/main/reversi_test.cpp#L751) |
| R7.7 | A CI script checks for broken links | Done | [1](https://github.com/richelbilderbeek/reversi/blob/main/reversi_test.cpp#L757) |
| R7.8 | A CI script checks that the Debian package installs, runs and uninstalls on clean Debian and Ubuntu systems | Done | [1](https://github.com/richelbilderbeek/reversi/blob/main/reversi_test.cpp#L763) |
| R7.9 | The game's code coverage is displayed as a badge in the root `README.md` file | Done | [1](https://github.com/richelbilderbeek/reversi/blob/main/reversi_test.cpp#L774) |

## 8. Website

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R8.1 | There is a Zensical website about the game, that is updated by a CI script | Done | [1](https://github.com/richelbilderbeek/reversi/blob/main/reversi_test.cpp#L782) |
| R8.2 | The 'Play' page has the game, playable in the browser | Done | [1](https://github.com/richelbilderbeek/reversi/blob/main/reversi_test.cpp#L789) |
| R8.3 | The 'Devlog' page has the posts of the devlog on itch.io, newest first | Done | [1](https://github.com/richelbilderbeek/reversi/blob/main/reversi_test.cpp#L796) |
| R8.4 | The visitors of each page are counted with GoatCounter, without using cookies | Done | [1](https://github.com/richelbilderbeek/reversi/blob/main/reversi_test.cpp#L804) |
| R8.5 | The website has a page called 'Screenshots', which shows screenshots of new features in later releases | Done | [1](https://github.com/richelbilderbeek/reversi/blob/main/reversi_test.cpp#L811), [2](screenshots/Reversi_3_0.png) |
| R8.6 | The website of the game matches the theme of the game and uses in-game sprites as elements of that theme | Done | [1](https://github.com/richelbilderbeek/reversi/blob/main/reversi_test.cpp#L828), [2](screenshots/website.png) |
| R8.7 | Upon a new release, the devlog post is posted to LinkedIn | To do | [1](https://github.com/richelbilderbeek/reversi/issues/1) |

<!-- markdownlint-enable MD013 -->
