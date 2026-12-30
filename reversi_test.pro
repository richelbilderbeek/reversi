# The tests of Reversi. Run with: ./reversi_test

lessThan(QT_MAJOR_VERSION, 6): error("Reversi needs Qt 6")

QT += core gui widgets
CONFIG += c++17

TARGET = reversi_test
TEMPLATE = app

!wasm:!msvc {
  QMAKE_CXXFLAGS += -Wall -Wextra -Wshadow -Wnon-virtual-dtor -pedantic -Werror
}

SOURCES += \
    reversi_test.cpp \
    qtreversiboard.cpp \
    qtreversiwindow.cpp \
    reversigame.cpp

HEADERS += \
    qtreversiboard.h \
    qtreversiwindow.h \
    reversigame.h

RESOURCES += reversi.qrc

QT += testlib
CONFIG += console
CONFIG -= app_bundle
