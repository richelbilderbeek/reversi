# Build

Reversi is programmed in C++17 and [Qt 6](https://www.qt.io).

On Debian or Ubuntu:

```bash
sudo apt install build-essential qt6-base-dev
qmake6 reversi.pro
make
./reversi
```

To build and run the tests:

```bash
qmake6 reversi_test.pro
make
./reversi_test
```

To build the Debian package:

```bash
sudo apt install build-essential debhelper qt6-base-dev
dpkg-buildpackage --build=binary --no-sign
```

To work on the game in Qt Creator, open `reversi.pro`.

See the workflow `.github/workflows/build_game.yaml`
for how the browser and Windows versions are built.
