#ifndef REVERSIGAME_H
#define REVERSIGAME_H

#include <vector>

/// What is on a square. Red is the first player, blue the second
enum class Square { empty, red, blue };

/// A place on the board, where (0, 0) is the top-left
struct Place
{
  int x;
  int y;
};

/// The rules of Reversi
class ReversiGame
{
public:
  /// Start a game on a board of size x size squares, with four pieces in the middle
  explicit ReversiGame(const int size = 8);

  /// Can the current player put a piece here?
  bool can_do_move(const Place& place) const;

  /// Must the current player pass, as he/she cannot do a move?
  bool can_pass() const;

  /// Count the squares that have this
  int count(const Square square) const;

  /// Put a piece of the current player here, which flips the flanked pieces.
  /// After this, the other player has the turn
  void do_move(const Place& place);

  /// Whose turn is it?
  Square get_current_player() const { return m_current_player; }

  /// All places where the current player can put a piece
  std::vector<Place> get_moves() const;

  int get_size() const { return m_size; }
  Square get_square(const Place& place) const;

  /// Is there no player that can do a move?
  bool is_over() const;

  /// Let the other player have the turn
  void pass();

private:
  Square m_current_player;
  int m_size;
  std::vector<Square> m_squares;

  /// Get the pieces of the other player that flip when putting a piece here
  std::vector<Place> get_flanked(const Place& place) const;
  bool is_on_board(const Place& place) const;
  void set_square(const Place& place, const Square square);
};

/// Get the color of the other player
Square get_other(const Square player);

#endif // REVERSIGAME_H
