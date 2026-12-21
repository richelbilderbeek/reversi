// Tests that play the game, also via the command line
#include <cstdlib>
#include <iostream>
#include <set>
#include <sstream>

#include <boost/test/unit_test.hpp>

#include "reversiboard.h"
#include "reversimenudialog.h"
#include "reversimove.h"
#include "reversiplayer.h"
#include "reversiwidget.h"

using namespace ribi;
using namespace ribi::reversi;

namespace {

///Lets std::cin read from a string and collects std::cout
struct Console
{
  explicit Console(const std::string& input = "")
    : m_in(input), m_out{},
      m_old_in{std::cin.rdbuf(m_in.rdbuf())},
      m_old_out{std::cout.rdbuf(m_out.rdbuf())}
  {
  }
  Console(const Console&) = delete;
  Console& operator=(const Console&) = delete;
  ~Console()
  {
    std::cin.rdbuf(m_old_in);
    std::cin.clear();
    std::cout.rdbuf(m_old_out);
  }
  std::string GetOutput() const { return m_out.str(); }
  private:
  std::istringstream m_in;
  std::ostringstream m_out;
  std::streambuf * const m_old_in;
  std::streambuf * const m_old_out;
};

///Play random moves until there is a winner
Winner PlayRandomGame(const int size)
{
  Widget w(size);
  for (int i = 0; i != 1000 && w.GetWinner() == Winner::no_winner; ++i)
  {
    const auto moves = w.GetValidMoves();
    //Prefer placing a piece over passing, which is always the last move
    const int n{static_cast<int>(moves.size())};
    w.DoMove(moves[n == 1 ? 0 : std::rand() % (n - 1)]);
  }
  return w.GetWinner();
}

} //~namespace

BOOST_AUTO_TEST_CASE(reversi_random_games_have_all_kinds_of_winners)
{
  std::srand(42);
  std::set<Winner> winners;
  for (int i = 0; i != 40; ++i)
  {
    winners.insert(PlayRandomGame(4));
  }
  BOOST_CHECK(winners.count(Winner::player1));
  BOOST_CHECK(winners.count(Winner::player2));
  BOOST_CHECK(winners.count(Winner::draw));
}

BOOST_AUTO_TEST_CASE(reversi_moves_are_parsed)
{
  BOOST_CHECK(!Move::Parse(""));
  BOOST_CHECK_EQUAL(Move::Parse("p")->ToStr(), "pass");
  BOOST_CHECK(Move::Parse("1,2"));
  BOOST_CHECK(!Move::Parse("a,b")); //Not a coordinat
  BOOST_CHECK(!Move::Parse(",1"));
  BOOST_CHECK(!Move::Parse("nonsense"));
}

BOOST_AUTO_TEST_CASE(reversi_players_and_widget_have_text)
{
  BOOST_CHECK_EQUAL(PlayerToStr(Player::player1), "player1");
  BOOST_CHECK_EQUAL(PlayerToStr(Player::player2), "player2");
  std::stringstream s;
  s << Widget(4);
  BOOST_CHECK(!s.str().empty());
  BOOST_CHECK(GetOtherPlayer(Player::player2) == Player::player1);
}

BOOST_AUTO_TEST_CASE(reversi_menu_dialog_plays_a_game)
{
  reversi::MenuDialog d;
  {
    //Hints, invalid input, an invalid move, a pass, a move, then quit
    Console c("hint\nnonsense\n0,0\np\n1,0\nquit\n");
    BOOST_CHECK_EQUAL(d.Execute({ "reversi" }), 0);
    BOOST_CHECK(c.GetOutput().find("Move is not allowed") != std::string::npos);
  }
  {
    //The end of the input ends the game
    Console c("");
    BOOST_CHECK_EQUAL(d.Execute({ "reversi", "--size", "6" }), 0);
    BOOST_CHECK_EQUAL(d.Execute({ "reversi", "-x", "4" }), 0);
    BOOST_CHECK(c.GetOutput().find("Warning") != std::string::npos);
  }
  {
    Console c;
    BOOST_CHECK_EQUAL(d.Execute({ "reversi", "-s", "4", "x" }), 1);
    BOOST_CHECK_EQUAL(d.Execute({ "reversi", "-s", "four" }), 1);
    BOOST_CHECK_EQUAL(d.Execute({ "reversi", "-s", "3" }), 1);
    BOOST_CHECK_EQUAL(d.Execute({ "reversi", "--about" }), 0);
    BOOST_CHECK_EQUAL(d.Execute({ "reversi", "--history" }), 0);
  }
}

BOOST_AUTO_TEST_CASE(reversi_console_game_is_played_until_game_over)
{
  //Find the moves of a full game, by always doing the first valid move
  Widget w(4);
  std::string input;
  while (w.GetWinner() == Winner::no_winner)
  {
    const auto move = w.GetValidMoves()[0];
    input += move->ToStr() + "\n";
    w.DoMove(move);
  }
  Console c(input);
  BOOST_CHECK_EQUAL(reversi::MenuDialog().Execute({ "reversi" }), 0);
  BOOST_CHECK(c.GetOutput().find("Game over") != std::string::npos);
}
