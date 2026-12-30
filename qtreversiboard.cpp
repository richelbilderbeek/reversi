#include "qtreversiboard.h"

#include <algorithm>
#include <cassert>

#include <QMouseEvent>
#include <QPainter>

namespace {

const QColor red(255, 0, 0);
const QColor blue(0, 0, 255);
const QColor even_square(32, 32, 32);
const QColor odd_square(64, 64, 64);

} // namespace

QtReversiBoard::QtReversiBoard(QWidget * parent)
  : QWidget(parent)
{
  setMinimumSize(200, 200);
}

QRect QtReversiBoard::get_board_rect() const
{
  const int size{std::min(width(), height())};
  return QRect((width() - size) / 2, (height() - size) / 2, size, size);
}

QRect QtReversiBoard::get_square_rect(const Place& place) const
{
  const QRect board{get_board_rect()};
  const int n{m_game.get_size()};
  const QPoint top_left(board.width() * place.x / n, board.height() * place.y / n);
  const QPoint next(board.width() * (place.x + 1) / n, board.height() * (place.y + 1) / n);
  return QRect(board.topLeft() + top_left, board.topLeft() + next - QPoint(1, 1));
}

void QtReversiBoard::mousePressEvent(QMouseEvent * event)
{
  const QPoint click{event->position().toPoint()};
  // Else, the click is next to a place where the player can put a piece
  for (const Place& place: m_game.get_moves())
  {
    if (!get_square_rect(place).contains(click)) continue;
    m_previous_games.push_back(m_game);
    m_game.do_move(place);
    update();
    emit game_changed();
    return;
  }
}

void QtReversiBoard::paintEvent(QPaintEvent *)
{
  QPainter painter(this);
  painter.setPen(Qt::black);
  const int n{m_game.get_size()};
  for (int y = 0; y != n; ++y)
  {
    for (int x = 0; x != n; ++x)
    {
      const Square square{m_game.get_square({x, y})};
      QColor color{(x + y) % 2 == 0 ? even_square : odd_square};
      if (square == Square::red) color = red;
      if (square == Square::blue) color = blue;
      painter.setBrush(color);
      painter.drawRect(get_square_rect({x, y}));
    }
  }
  // The places where the current player can put a piece have a dot
  painter.setRenderHint(QPainter::Antialiasing);
  painter.setBrush(m_game.get_current_player() == Square::red ? red : blue);
  for (const Place& place: m_game.get_moves())
  {
    const QRect square{get_square_rect(place)};
    const int radius{square.width() / 8};
    painter.drawEllipse(square.center(), radius, radius);
  }
}

void QtReversiBoard::pass()
{
  assert(m_game.can_pass());
  m_previous_games.push_back(m_game);
  m_game.pass();
  update();
  emit game_changed();
}

void QtReversiBoard::start(const int size)
{
  m_game = ReversiGame(size);
  m_previous_games.clear();
  update();
  emit game_changed();
}

void QtReversiBoard::undo()
{
  assert(can_undo());
  m_game = m_previous_games.back();
  m_previous_games.pop_back();
  update();
  emit game_changed();
}
