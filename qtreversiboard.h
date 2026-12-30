#ifndef QTREVERSIBOARD_H
#define QTREVERSIBOARD_H

#include <vector>

#include <QWidget>

#include "reversigame.h"

/// Shows the board. Click on a square to put a piece there
class QtReversiBoard : public QWidget
{
  Q_OBJECT

public:
  explicit QtReversiBoard(QWidget * parent = nullptr);

  bool can_undo() const { return !m_previous_games.empty(); }
  const ReversiGame& get_game() const { return m_game; }

  /// The square area in the middle of the widget that has the board
  QRect get_board_rect() const;

  QSize sizeHint() const override { return QSize(400, 400); }
  void start(const int size);
  void pass();

  /// Undo the last move or pass
  void undo();

signals:
  /// There is a new game, or something has been done in the game
  void game_changed();

protected:
  void mousePressEvent(QMouseEvent * event) override;
  void paintEvent(QPaintEvent * event) override;

private:
  ReversiGame m_game;

  /// The games before each move, where the last one is the most recent
  std::vector<ReversiGame> m_previous_games;

  QRect get_square_rect(const Place& place) const;
};

#endif // QTREVERSIBOARD_H
