# The game Reversi

lessThan(QT_MAJOR_VERSION, 6): error("Reversi needs Qt 6")

QT += core gui widgets
CONFIG += c++17

TARGET = reversi
TEMPLATE = app

!wasm:!msvc {
  QMAKE_CXXFLAGS += -Wall -Wextra -Wshadow -Wnon-virtual-dtor -pedantic -Werror
}

SOURCES += \
    main.cpp \
    qtreversiboard.cpp \
    qtreversiwindow.cpp \
    reversigame.cpp

HEADERS += \
    qtreversiboard.h \
    qtreversiwindow.h \
    reversigame.h

RESOURCES += reversi.qrc
