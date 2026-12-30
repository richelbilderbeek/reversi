#include "reversigame.h"

#include <algorithm>
#include <cassert>

Square get_other(const Square player)
{
  return player == Square::red ? Square::blue : Square::red;
}

ReversiGame::ReversiGame(const int size)
  : m_current_player{Square::red},
    m_size{size},
    m_squares(size * size, Square::empty)
{
  assert(size >= 4);
  assert(size % 2 == 0);
  const int middle{size / 2};
  set_square({middle - 1, middle - 1}, Square::red);
  set_square({middle, middle}, Square::red);
  set_square({middle, middle - 1}, Square::blue);
  set_square({middle - 1, middle}, Square::blue);
}

bool ReversiGame::can_do_move(const Place& place) const
{
  if (get_square(place) != Square::empty) return false;
  const std::vector<Place> flanked{get_flanked(place)};
  return !flanked.empty();
}

bool ReversiGame::can_pass() const
{
  const std::vector<Place> moves{get_moves()};
  return moves.empty() && !is_over();
}

int ReversiGame::count(const Square square) const
{
  return static_cast<int>(std::count(m_squares.begin(), m_squares.end(), square));
}

void ReversiGame::do_move(const Place& place)
{
  assert(can_do_move(place));
  for (const Place& flanked: get_flanked(place)) set_square(flanked, m_current_player);
  set_square(place, m_current_player);
  m_current_player = get_other(m_current_player);
}

std::vector<Place> ReversiGame::get_flanked(const Place& place) const
{
  std::vector<Place> flanked;
  for (int i = 0; i != 9; ++i)
  {
    // The eight directions. The one in the middle does not find anything
    const int dx{(i % 3) - 1};
    const int dy{(i / 3) - 1};
    std::vector<Place> line;
    Place next{place.x + dx, place.y + dy};
    while (is_on_board(next) && get_square(next) == get_other(m_current_player))
    {
      line.push_back(next);
      next = Place{next.x + dx, next.y + dy};
    }
    // The line must end with a piece of the current player
    if (is_on_board(next) && get_square(next) == m_current_player)
    {
      flanked.insert(flanked.end(), line.begin(), line.end());
    }
  }
  return flanked;
}

std::vector<Place> ReversiGame::get_moves() const
{
  std::vector<Place> moves;
  for (int i = 0; i != m_size * m_size; ++i)
  {
    const Place place{i % m_size, i / m_size};
    if (can_do_move(place)) moves.push_back(place);
  }
  return moves;
}

Square ReversiGame::get_square(const Place& place) const
{
  assert(is_on_board(place));
  return m_squares[(place.y * m_size) + place.x];
}

bool ReversiGame::is_on_board(const Place& place) const
{
  const bool is_x_valid{place.x >= 0 && place.x < m_size};
  const bool is_y_valid{place.y >= 0 && place.y < m_size};
  return is_x_valid && is_y_valid;
}

bool ReversiGame::is_over() const
{
  ReversiGame other{*this};
  other.pass();
  const std::vector<Place> moves{get_moves()};
  const std::vector<Place> other_moves{other.get_moves()};
  return moves.empty() && other_moves.empty();
}

void ReversiGame::pass()
{
  m_current_player = get_other(m_current_player);
}

void ReversiGame::set_square(const Place& place, const Square square)
{
  assert(is_on_board(place));
  m_squares[(place.y * m_size) + place.x] = square;
}
