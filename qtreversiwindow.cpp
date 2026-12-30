#include "qtreversiwindow.h"

#include <memory>

#include <QComboBox>
#include <QHBoxLayout>
#include <QIcon>
#include <QLabel>
#include <QMessageBox>
#include <QPushButton>
#include <QVBoxLayout>

#include "qtreversiboard.h"

namespace {

QPushButton * create_button(const QString& text, QWidget * const parent)
{
  return std::make_unique<QPushButton>(text, parent).release();
}

QString to_text(const Square player)
{
  return player == Square::red ? "Red" : "Blue";
}

/// Describe who has won
QString get_result(const ReversiGame& game)
{
  const int difference{game.count(Square::red) - game.count(Square::blue)};
  if (difference == 0) return "Draw";
  return to_text(difference > 0 ? Square::red : Square::blue) + " wins";
}

} // namespace

QtReversiWindow::QtReversiWindow(QWidget * parent)
  : QWidget(parent),
    m_board{std::make_unique<QtReversiBoard>(this).release()},
    m_status{std::make_unique<QLabel>(this).release()},
    m_button_pass{create_button("&Pass", this)},
    m_button_undo{create_button("&Undo", this)},
    m_size{std::make_unique<QComboBox>(this).release()}
{
  setWindowTitle("Reversi");
  setWindowIcon(QIcon(":/images/ReversiIcon.png"));
  setStyleSheet(
    "QWidget { background-color: rgb(0, 96, 0); color: white; }"
    "QPushButton:disabled { color: gray; }"
  );
  m_status->setAlignment(Qt::AlignCenter);
  QFont font{m_status->font()};
  font.setPointSize(14);
  m_status->setFont(font);
  for (int size = 4; size <= 10; size += 2) m_size->addItem(QString("%1 x %1").arg(size), size);
  m_size->setCurrentText("8 x 8");
  QPushButton * const button_start{create_button("&New game", this)};
  QPushButton * const button_about{create_button("&About", this)};

  QHBoxLayout * const buttons{std::make_unique<QHBoxLayout>().release()};
  buttons->addWidget(m_button_pass);
  buttons->addWidget(m_button_undo);
  buttons->addWidget(m_size);
  buttons->addWidget(button_start);
  buttons->addWidget(button_about);
  QVBoxLayout * const layout{std::make_unique<QVBoxLayout>(this).release()};
  layout->addWidget(m_status);
  layout->addWidget(m_board, 1);
  layout->addLayout(buttons);

  connect(m_board, &QtReversiBoard::game_changed, this, &QtReversiWindow::show_status);
  connect(m_button_pass, &QPushButton::clicked, m_board, &QtReversiBoard::pass);
  connect(m_button_undo, &QPushButton::clicked, m_board, &QtReversiBoard::undo);
  connect(button_start, &QPushButton::clicked, this, &QtReversiWindow::start);
  connect(button_about, &QPushButton::clicked, this, &QtReversiWindow::show_about);
  start();
}

QString QtReversiWindow::get_version()
{
  return "3.0";
}

void QtReversiWindow::show_about()
{
  QMessageBox * const box{std::make_unique<QMessageBox>(this).release()};
  box->setAttribute(Qt::WA_DeleteOnClose);
  box->setWindowTitle("About Reversi");
  box->setIconPixmap(QPixmap(":/images/ReversiIcon.png"));
  box->setText(
    "<p><b>Reversi " + get_version() + "</b></p>"
    "<p>(C) 2007-2026 Richèl Bilderbeek</p>"
    "<p>https://richelbilderbeek.github.io/reversi</p>"
    "<p>License: GPL 3.0</p>"
    "<p><b>History</b></p>"
    "<p>2010-09-24: version 1.0: uses Qt<br/>"
    "2015-12-17: version 2.0: moved to own GitHub<br/>"
    "2026-12-30: version 3.0: undo moves</p>"
  );
  // This does not wait for the box to close, as that does not work in the browser
  box->open();
}

void QtReversiWindow::show_status()
{
  const ReversiGame& game{m_board->get_game()};
  const QString player{to_text(game.get_current_player())};
  const QString score{QString("Red %1 - %2 Blue").arg(game.count(Square::red)).arg(game.count(Square::blue))};
  QString status{player + " to move. " + score};
  if (game.can_pass()) status = player + " must pass. " + score;
  if (game.is_over()) status = "Game over: " + get_result(game) + "! " + score;
  m_status->setText(status);
  m_button_pass->setEnabled(game.can_pass());
  m_button_undo->setEnabled(m_board->can_undo());
}

void QtReversiWindow::start()
{
  m_board->start(m_size->currentData().toInt());
}
