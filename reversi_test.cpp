// The test of each requirement of Reversi, see docs/requirements.md
#include <QtTest>

#include <algorithm>
#include <cstdlib>
#include <map>
#include <set>

#include <QComboBox>
#include <QDir>
#include <QFile>
#include <QImage>
#include <QLabel>
#include <QMessageBox>
#include <QPushButton>
#include <QRegularExpression>

#include "qtreversiboard.h"
#include "qtreversiwindow.h"
#include "reversigame.h"

namespace {

/// Read a file in the repository, found from the current folder
QByteArray read_bytes(const QString& filename)
{
  QDir folder{QDir::current()};
  while (!folder.exists("docs/requirements.md"))
  {
    if (!folder.cdUp()) throw std::runtime_error("Run in the repository");
  }
  QFile file{folder.filePath(filename)};
  if (!file.open(QIODevice::ReadOnly))
  {
    throw std::runtime_error("Cannot read " + filename.toStdString());
  }
  return file.readAll();
}

/// Read a text file in the repository
QString read(const QString& filename) { return QString::fromUtf8(read_bytes(filename)); }

/// A row in a table of requirements
struct requirement
{
  QString id;
  QString text;
  QString status;
  QString proof;
};

QList<requirement> read_requirements()
{
  QList<requirement> requirements;
  const QRegularExpression row(R"(^\| (R\d\S*) \| (.*) \| ([^|]*) \| ([^|]*) \|$)");
  for (const QString& line: read("docs/requirements.md").split('\n'))
  {
    const auto match = row.match(line);
    if (match.hasMatch())
    {
      requirements.push_back(
        {match.captured(1), match.captured(2), match.captured(3), match.captured(4)}
      );
    }
  }
  return requirements;
}

/// All first captures of a regular expression in a text
QStringList find_all(const QString& text, const QString& pattern)
{
  QStringList found;
  const QRegularExpression regex(pattern, QRegularExpression::MultilineOption);
  for (const auto& match: regex.globalMatch(text)) found << match.captured(1);
  return found;
}

/// The section headings, without '## '
QStringList read_headings()
{
  return find_all(read("docs/requirements.md"), "^## (.*)$");
}

/// The requirements that cannot be tested by code, for example because these are
/// a matter of taste. These have another kind of proof, such as a closed GitHub issue
const std::set<QString> untestable_requirements{"R2.4"};

/// Where a requirement is tested, as 'filename#Lline'
std::multimap<QString, QString> find_requirement_tests()
{
  std::multimap<QString, QString> tests;
  const QRegularExpression documentation(R"(^ */// Tests (R[\d.]*\d): )");
  const QStringList lines{read("reversi_test.cpp").split('\n')};
  for (int i = 0; i != lines.size(); ++i)
  {
    const auto match = documentation.match(lines[i]);
    if (match.hasMatch())
    {
      tests.insert({match.captured(1), "reversi_test.cpp#L" + QString::number(i + 1)});
    }
  }
  return tests;
}

/// Show the board as text, such as "..../.RB./.BR./...."
QString to_text(const ReversiGame& game)
{
  QString text;
  for (int y = 0; y != game.get_size(); ++y)
  {
    if (y != 0) text += '/';
    for (int x = 0; x != game.get_size(); ++x) text += QString(".RB")[static_cast<int>(game.get_square({x, y}))];
  }
  return text;
}

/// Do the first or last move that can be done, or pass
void do_any_move(ReversiGame& game, const bool is_first)
{
  const std::vector<Place> moves{game.get_moves()};
  if (moves.empty()) game.pass();
  else game.do_move(is_first ? moves.front() : moves.back());
}

/// Play games in which the choices are different, until something is true after a move
template <class Function> ReversiGame play_until(const int size, const Function& is_done)
{
  for (int seed = 0; seed != 10000; ++seed)
  {
    ReversiGame game(size);
    for (int bits = seed; !game.is_over(); bits = (bits / 2) + ((bits % 2) * 8192))
    {
      do_any_move(game, bits % 2 == 0);
      if (is_done(game)) return game;
    }
  }
  qFatal("No such game");
}

QPoint get_center(const QtReversiBoard& board, const Place& place)
{
  const QRect rect{board.get_board_rect()};
  const int n{board.get_game().get_size()};
  return rect.topLeft() + QPoint(((2 * place.x) + 1) * rect.width() / (2 * n), ((2 * place.y) + 1) * rect.height() / (2 * n));
}

void click(QtReversiBoard& board, const Place& place)
{
  QTest::mouseClick(&board, Qt::LeftButton, {}, get_center(board, place));
}

/// The parts of the window that a user sees
struct Parts
{
  explicit Parts(const QtReversiWindow& window)
    : board{*window.findChild<QtReversiBoard *>()}, status{*window.findChild<QLabel *>()}, size{*window.findChild<QComboBox *>()}
  {
    for (QPushButton * const button: window.findChildren<QPushButton *>()) buttons[button->text().remove('&')] = button;
  }
  QtReversiBoard& board;
  const QLabel& status;
  QComboBox& size;
  std::map<QString, QPushButton *> buttons;
};

} // namespace

class reversi_test : public QObject
{
  Q_OBJECT

private slots:

  /// Tests R1.1: All requirements are kept in `docs/requirements.md`, in a table for each section
  void requirements_are_in_a_table_per_section()
  {
    QVERIFY(!read_requirements().isEmpty());
    const QStringList tables{find_all(read("docs/requirements.md"), R"(^(\| ID \|.*)$)")};
    QCOMPARE(tables.size(), read_headings().size());
  }

  /// Tests R1.1.1: A table of requirements has the columns 'ID' (such as `R1.1`), 'Requirement' (its text), 'Status' and 'Proof'
  void requirements_tables_have_the_same_columns()
  {
    for (const QString& header: find_all(read("docs/requirements.md"), R"(^(\| ID \|.*)$)"))
    {
      QCOMPARE(header, QString("| ID | Requirement | Status | Proof |"));
    }
  }

  /// Tests R1.1.2: The status of a requirement is 'Done' or 'To do'
  void requirements_have_a_valid_status()
  {
    for (const requirement& r: read_requirements())
    {
      QVERIFY2(r.status == "Done" || r.status == "To do", qPrintable(r.id));
    }
  }

  /// Tests R1.1.3: The proof is a test, a screenshot or a GitHub issue
  void requirements_have_valid_proof()
  {
    const QRegularExpression valid(
      R"(^(https://github\.com/richelbilderbeek/reversi/(blob/main/reversi_test\.cpp#L\d+|issues/\d+)|(screenshots/)?\w+\.png)$)"
    );
    for (const requirement& r: read_requirements())
    {
      const QStringList links{find_all(r.proof, R"(\[\d+\]\(([^)]*)\))")};
      QVERIFY2(!links.isEmpty(), qPrintable(r.id));
      for (const QString& link: links) QVERIFY2(valid.match(link).hasMatch(), qPrintable(r.id));
    }
  }

  /// Tests R1.1.4: The pieces of proof are numbered, e.g. '1, 2, 3'
  void requirements_proof_is_numbered()
  {
    for (const requirement& r: read_requirements())
    {
      const QStringList numbers{find_all(r.proof, R"(\[([^\]]*)\])")};
      for (int i = 0; i != numbers.size(); ++i)
      {
        QVERIFY2(numbers[i] == QString::number(i + 1), qPrintable(r.id));
      }
    }
  }

  /// Tests R1.1.5: The proof for a requirement with the 'To do' status always links to a GitHub issue
  void requirements_to_do_have_an_issue()
  {
    for (const requirement& r: read_requirements())
    {
      QVERIFY2(r.status == "Done" || r.proof.contains("/issues/"), qPrintable(r.id));
    }
  }

  /// Tests R1.2: Each requirement has a number, `Ra.b` or `Ra.b.c`
  void requirements_have_a_number()
  {
    const QRegularExpression number(R"(^R\d+\.\d+(\.\d+)?$)");
    for (const requirement& r: read_requirements())
    {
      QVERIFY2(number.match(r.id).hasMatch(), qPrintable(r.id));
    }
  }

  /// Tests R1.2.1: Each requirement that is done, and can be tested by code, is tested by one test
  void requirements_are_tested_by_one_test()
  {
    const auto tests = find_requirement_tests();
    std::set<QString> ids;
    for (const requirement& r: read_requirements())
    {
      ids.insert(r.id);
      if (r.status != "Done") continue;
      const std::size_t n_tests{untestable_requirements.count(r.id) ? 0u : 1u};
      QVERIFY2(tests.count(r.id) == n_tests, qPrintable(r.id));
    }
    for (const auto& test: tests) QVERIFY2(ids.count(test.first) == 1, qPrintable(test.first));
  }

  /// Tests R1.3: The sections, requirements and their parts are numbered successively
  void requirements_are_numbered_successively()
  {
    int section{0};
    int place{0};
    int part{0};
    for (const QString& line: read("docs/requirements.md").split('\n'))
    {
      if (line.startsWith("## "))
      {
        ++section;
        place = 0;
        QVERIFY2(line.startsWith(QString("## %1. ").arg(section)), qPrintable(line));
      }
      const QStringList ids{find_all(line, R"(^\| (R\d\S*) \|)")};
      if (ids.isEmpty()) continue;
      const bool is_part{ids[0].count('.') == 2};
      part = is_part ? part + 1 : 0;
      if (!is_part) ++place;
      QString expected{QString("R%1.%2").arg(section).arg(place)};
      if (is_part) expected += QString(".%1").arg(part);
      QCOMPARE(ids[0], expected);
    }
  }

  /// Tests R1.4: When a requirement mentions another section, it links to that section
  void requirements_link_to_other_sections()
  {
    QStringList anchors;
    for (const QString& heading: read_headings())
    {
      anchors << heading.toLower().remove(QRegularExpression("[^a-z0-9 ]")).replace(' ', '-');
    }
    // The names of sections, with the number of that section
    const std::map<QString, QString> names{{"the screen", "R4."}, {"the website", "R8."}};
    for (const requirement& r: read_requirements())
    {
      for (const QString& anchor: find_all(r.text, R"(\]\(#([^)]*)\))"))
      {
        QVERIFY2(anchors.contains(anchor), qPrintable(r.id + ": " + anchor));
      }
      QString without_links{r.text.toLower()};
      without_links.remove(QRegularExpression(R"(\[[^\]]*\]\(#[^)]*\))"));
      for (const auto& name: names)
      {
        if (r.id.startsWith(name.second)) continue;
        QVERIFY2(!without_links.contains(name.first), qPrintable(r.id + ": " + name.first));
      }
    }
  }

  /// Tests R2.1: Reversi is a clone of the classic board game, for two players
  void game_is_reversi()
  {
    QVERIFY(read("docs/README.md").contains("Reversi is a clone of the classic board game,\nfor two players"));
  }

  /// Tests R2.2: The goal is to have the most pieces of your color on the board when the game ends
  void goal_is_to_have_most_pieces()
  {
    QVERIFY(read("docs/README.md").contains("The goal is to have the most pieces of your color on the board"));
  }

  /// Tests R2.3: The game is played by clicking with the mouse
  void game_is_played_with_the_mouse()
  {
    QtReversiBoard board;
    const QString before{to_text(board.get_game())};
    QTest::keyClick(&board, Qt::Key_Space);
    click(board, {0, 0});
    QCOMPARE(to_text(board.get_game()), before);
    click(board, board.get_game().get_moves()[0]);
    QVERIFY(to_text(board.get_game()) != before);
  }

  /// Tests R3.1: The game starts with four pieces in the middle: two of each color, at opposite corners. Red starts
  void game_starts_with_four_pieces()
  {
    QCOMPARE(to_text(ReversiGame(4)), QString("..../.RB./.BR./...."));
    QCOMPARE(to_text(ReversiGame(6)), QString("....../....../..RB../..BR../....../......"));
    QCOMPARE(ReversiGame().get_current_player(), Square::red);
  }

  /// Tests R3.2: A piece can only be put on an empty square where it flanks one or more pieces of the other player
  void pieces_must_flank()
  {
    ReversiGame game(4);
    std::set<std::pair<int, int>> places;
    for (const Place& place: game.get_moves()) places.insert({place.x, place.y});
    QCOMPARE(places, (std::set<std::pair<int, int>>{{2, 0}, {3, 1}, {0, 2}, {1, 3}}));
    // A square that has a piece and a corner that flanks nothing
    QVERIFY(!game.can_do_move({1, 1}));
    QVERIFY(!game.can_do_move({0, 0}));
    // Diagonally
    game.do_move({2, 0});
    QVERIFY(game.can_do_move({3, 0}));
    QVERIFY(game.can_do_move({1, 0}));
    QVERIFY(game.can_do_move({3, 2}));
  }

  /// Tests R3.3: All flanked pieces get the current player's color
  void flanked_pieces_flip()
  {
    ReversiGame game(4);
    game.do_move({2, 0});
    QCOMPARE(to_text(game), QString("..R./.RR./.BR./...."));
    QCOMPARE(game.get_current_player(), Square::blue);
    game.do_move({3, 0});
    QCOMPARE(to_text(game), QString("..RB/.RB./.BR./...."));
    // In all games: a piece flips if, and only if, it is between the new piece
    // and a piece of the same color, with only pieces of the other player between these
    for (int seed = 0; seed != 20; ++seed)
    {
      ReversiGame before;
      for (int bits = seed; !before.is_over(); bits = ((bits * 5) + 1) % 100000)
      {
        const std::vector<Place> moves{before.get_moves()};
        ReversiGame after{before};
        if (moves.empty())
        {
          before.pass();
          continue;
        }
        const Place move{moves[(bits / 8) % moves.size()]};
        after.do_move(move);
        const Square player{before.get_current_player()};
        QString expected{to_text(before)};
        for (int i = 0; i != 64; ++i)
        {
          const int dx{(i % 8) - move.x};
          const int dy{(i / 8) - move.y};
          const int distance{std::max(std::abs(dx), std::abs(dy))};
          const bool is_line{dx == 0 || dy == 0 || std::abs(dx) == std::abs(dy)};
          if (!is_line || distance < 2 || before.get_square({i % 8, i / 8}) != player) continue;
          const auto get_between = [&](const int step) { return Place{move.x + (dx / distance * step), move.y + (dy / distance * step)}; };
          bool is_flanked{true};
          for (int step = 1; step != distance; ++step) is_flanked = is_flanked && before.get_square(get_between(step)) == get_other(player);
          if (!is_flanked) continue;
          for (int step = 1; step != distance; ++step) expected[(get_between(step).y * 9) + get_between(step).x] = player == Square::red ? 'R' : 'B';
        }
        expected[(move.y * 9) + move.x] = player == Square::red ? 'R' : 'B';
        QCOMPARE(to_text(after), expected);
        before = after;
      }
    }
  }

  /// Tests R3.4: A player that cannot put a piece must pass. Else, a player cannot pass
  void player_must_pass()
  {
    QVERIFY(!ReversiGame().can_pass());
    const ReversiGame game{play_until(4, [](const ReversiGame& next) { return next.can_pass(); })};
    QVERIFY(game.get_moves().empty());
    ReversiGame next{game};
    next.pass();
    QVERIFY(!next.get_moves().empty());
    QVERIFY(next.get_current_player() != game.get_current_player());
    QCOMPARE(to_text(next), to_text(game));
  }

  /// Tests R3.5: The game ends when neither player can put a piece. The player with the most pieces wins
  void most_pieces_win()
  {
    std::set<QString> results;
    for (int i = 0; i != 1000 && results.size() < 3; ++i)
    {
      QtReversiWindow window;
      const Parts parts(window);
      parts.size.setCurrentText("4 x 4");
      parts.buttons.at("New game")->click();
      const ReversiGame& game{parts.board.get_game()};
      for (int bits = i; !game.is_over(); bits = (bits / 2) + ((bits % 2) * 1024))
      {
        const std::vector<Place> moves{game.get_moves()};
        if (moves.empty()) parts.buttons.at("Pass")->click();
        else click(parts.board, bits % 2 == 0 ? moves.front() : moves.back());
      }
      const int n_red{game.count(Square::red)};
      const int n_blue{game.count(Square::blue)};
      const QString result{n_red == n_blue ? "Draw" : (n_red > n_blue ? "Red wins" : "Blue wins")};
      QCOMPARE(parts.status.text(), QString("Game over: %1! Red %2 - %3 Blue").arg(result).arg(n_red).arg(n_blue));
      QVERIFY(!parts.buttons.at("Pass")->isEnabled());
      results.insert(result);
    }
    QCOMPARE(static_cast<int>(results.size()), 3);
  }

  /// Tests R3.6: The board can have 4 x 4, 6 x 6, 8 x 8 or 10 x 10 squares
  void board_has_sizes()
  {
    QtReversiWindow window;
    const Parts parts(window);
    QCOMPARE(parts.board.get_game().get_size(), 8);
    QCOMPARE(parts.size.count(), 4);
    for (int i = 0; i != 4; ++i)
    {
      parts.size.setCurrentIndex(i);
      parts.buttons.at("New game")->click();
      const int size{parts.board.get_game().get_size()};
      QCOMPARE(size, 4 + (2 * i));
      QCOMPARE(parts.size.currentText(), QString("%1 x %1").arg(size));
      QCOMPARE(parts.board.get_game().count(Square::empty), (size * size) - 4);
    }
  }

  /// Tests R3.7: One can undo all moves of a game
  void moves_can_be_undone()
  {
    QtReversiWindow window;
    const Parts parts(window);
    parts.size.setCurrentText("4 x 4");
    parts.buttons.at("New game")->click();
    const QPushButton& undo{*parts.buttons.at("Undo")};
    QVERIFY(!undo.isEnabled());
    // Play a game in which a player must pass
    const ReversiGame& game{parts.board.get_game()};
    QStringList boards;
    std::vector<Square> players;
    bool has_passed{false};
    for (int bits = 1; !game.is_over() || !has_passed; bits = ((bits * 5) + 3) % 100003)
    {
      if (game.is_over())
      {
        parts.buttons.at("New game")->click();
        QVERIFY(!undo.isEnabled());
        boards.clear();
        players.clear();
      }
      boards << to_text(game);
      players.push_back(game.get_current_player());
      has_passed = has_passed || game.can_pass();
      const std::vector<Place> moves{game.get_moves()};
      if (moves.empty()) parts.buttons.at("Pass")->click();
      else click(parts.board, moves[(bits / 8) % moves.size()]);
      QVERIFY(undo.isEnabled());
    }
    QVERIFY(has_passed);
    while (!boards.isEmpty())
    {
      parts.buttons.at("Undo")->click();
      QCOMPARE(to_text(game), boards.takeLast());
      QCOMPARE(game.get_current_player(), players[boards.size()]);
    }
    QVERIFY(!undo.isEnabled());
  }

  /// Tests R4.1: The squares of the players are red and blue, the empty squares are dark
  void squares_have_colors()
  {
    QtReversiBoard board;
    board.resize(400, 400);
    const QImage image{board.grab().toImage()};
    const auto get_color = [&](const Place& place) { return image.pixelColor(get_center(board, place)); };
    QCOMPARE(get_color({3, 3}), QColor(255, 0, 0));
    QCOMPARE(get_color({4, 3}), QColor(0, 0, 255));
    QVERIFY(get_color({0, 0}).lightness() < 70);
    QVERIFY(get_color({1, 0}).lightness() < 70);
    QVERIFY(get_color({0, 0}) != get_color({1, 0}));
  }

  /// Tests R4.2: Dots in the current player's color show where he/she can put a piece
  void dots_show_the_moves()
  {
    QtReversiBoard board;
    board.resize(400, 400);
    for (const QColor& color: { QColor(255, 0, 0), QColor(0, 0, 255) })
    {
      const QImage image{board.grab().toImage()};
      const ReversiGame& game{board.get_game()};
      for (int i = 0; i != 64; ++i)
      {
        const Place place{i % 8, i / 8};
        if (game.get_square(place) != Square::empty) continue;
        const QPoint center{get_center(board, place)};
        QCOMPARE(image.pixelColor(center) == color, game.can_do_move(place));
        // The rest of the square is dark
        QVERIFY(image.pixelColor(center + QPoint(18, 18)).lightness() < 70);
      }
      click(board, game.get_moves()[0]);
    }
  }

  /// Tests R4.3: The text above the board shows whose turn it is, if one must pass, the score and, at the end, who has won
  void text_shows_the_status()
  {
    QtReversiWindow window;
    const Parts parts(window);
    QCOMPARE(parts.status.text(), QString("Red to move. Red 2 - 2 Blue"));
    click(parts.board, parts.board.get_game().get_moves()[0]);
    QCOMPARE(parts.status.text(), QString("Blue to move. Red 4 - 1 Blue"));
    // Play until a player must pass
    parts.size.setCurrentText("4 x 4");
    const ReversiGame& game{parts.board.get_game()};
    for (int i = 0; i != 1000 && !game.can_pass(); ++i)
    {
      parts.buttons.at("New game")->click();
      for (int bits = i; !game.get_moves().empty(); bits = (bits / 2) + ((bits % 2) * 1024))
      {
        QVERIFY(!parts.buttons.at("Pass")->isEnabled());
        click(parts.board, bits % 2 == 0 ? game.get_moves().front() : game.get_moves().back());
      }
    }
    QVERIFY(parts.status.text().contains(" must pass. Red "));
    QVERIFY(parts.buttons.at("Pass")->isEnabled());
    parts.buttons.at("Pass")->click();
    QVERIFY(parts.status.text().contains(" to move. Red "));
    // The end of the game is tested at R3.5
  }

  /// Tests R4.4: The buttons below the board are 'Pass', 'Undo', the size of the board, 'New game' and 'About'
  void buttons_are_below_the_board()
  {
    QtReversiWindow window;
    window.show();
    const Parts parts(window);
    QCOMPARE(static_cast<int>(parts.buttons.size()), 4);
    int x{0};
    for (const QWidget * const widget: std::vector<const QWidget *>{parts.buttons.at("Pass"), parts.buttons.at("Undo"), &parts.size, parts.buttons.at("New game"), parts.buttons.at("About")})
    {
      QVERIFY(widget->y() > parts.board.geometry().bottom());
      QVERIFY(widget->x() > x);
      x = widget->x();
    }
    QVERIFY(parts.status.geometry().bottom() < parts.board.y());
  }

  /// Tests R4.5: The board is square and scales to the size of the window
  void board_scales()
  {
    QtReversiBoard board;
    for (const QSize& size: { QSize(300, 300), QSize(700, 500), QSize(300, 600) })
    {
      board.resize(size);
      board.start(8);
      const int expected{std::min(size.width(), size.height())};
      QCOMPARE(board.get_board_rect().size(), QSize(expected, expected));
      QVERIFY(std::abs(board.get_board_rect().center().x() - (size.width() / 2)) < 2);
      QCOMPARE(board.grab().toImage().pixelColor(get_center(board, {3, 3})), QColor(255, 0, 0));
      click(board, {5, 3});
      QCOMPARE(board.get_game().get_square({5, 3}), Square::red);
    }
  }

  /// Tests R4.6: 'About' shows the version of the game, its history and its license
  void about_shows_the_version()
  {
    QtReversiWindow window;
    window.show();
    Parts(window).buttons.at("About")->click();
    const auto about = window.findChild<QMessageBox *>();
    QVERIFY(about && about->isVisible());
    const QString version{QtReversiWindow::get_version()};
    QVERIFY(about->text().contains("Reversi " + version));
    QVERIFY(about->text().contains("version " + version + ":"));
    QVERIFY(about->text().contains("version 1.0:"));
    QVERIFY(about->text().contains("GPL 3.0"));
  }

  /// Tests R5.1: The code is at <https://github.com/richelbilderbeek/reversi>
  void code_is_on_github()
  {
    QVERIFY(read("zensical.toml").contains("repo_url = \"https://github.com/richelbilderbeek/reversi\""));
  }

  /// Tests R5.2: Written in C++17
  void code_is_cpp17()
  {
    QCOMPARE(__cplusplus / 100, 2017L);
  }

  /// Tests R5.3: The game uses Qt 6
  void game_uses_qt6()
  {
    QCOMPARE(QT_VERSION_MAJOR, 6);
    QVERIFY(read("reversi.pro").contains("lessThan(QT_MAJOR_VERSION, 6): error"));
  }

  /// Tests R5.4: The game is free software, with the GPL 3.0 license
  void license_is_gpl3()
  {
    QVERIFY(read("LICENSE").contains("GNU GENERAL PUBLIC LICENSE"));
    QVERIFY(read("LICENSE").contains("Version 3"));
  }

  /// Tests R5.5: Reversi has a 100% code coverage
  void code_coverage_is_complete()
  {
    // No line of the code is excluded from being measured
    QDir folder{QDir::current()};
    while (!folder.exists("docs/requirements.md")) QVERIFY(folder.cdUp());
    for (const QString& filename: folder.entryList({"*.cpp", "*.h"}))
    {
      if (filename.endsWith("_test.cpp")) continue;
      QVERIFY2(!read(filename).contains("_EXCL_"), qPrintable(filename));
      QVERIFY2(!read(".github/workflows/check_build.yaml").contains(filename), qPrintable(filename));
    }
    const QString script{read(".github/workflows/check_build.yaml")};
    for (const QString text: { "--fail-under-line 100", "--fail-under-branch 100", "start_and_close_game.sh" })
    {
      QVERIFY2(script.contains(text), qPrintable(text));
    }
  }

  /// Tests R5.6: The proof of a requirement that is tested by code is a direct link to its test
  void requirements_link_to_their_test()
  {
    const auto tests = find_requirement_tests();
    for (const requirement& r: read_requirements())
    {
      if (r.status != "Done" || untestable_requirements.count(r.id)) continue;
      const auto test = tests.find(r.id);
      QVERIFY2(test != tests.end(), qPrintable(r.id));
      // If this fails, run 'scripts/update_requirements_proof.py'
      QVERIFY2(r.proof.contains("/blob/main/" + test->second + ")"), qPrintable(r.id));
    }
  }

  /// Tests R6.1: The game is cross-platform: it runs on Linux and Windows
  void game_runs_on_linux_and_windows()
  {
    QVERIFY(read(".github/workflows/build_game.yaml").contains("build_desktop:"));
    QVERIFY(read(".github/workflows/build_game.yaml").contains("build_windows:"));
  }

  /// Tests R6.2: The Windows version can be downloaded and runs without installing Qt
  void windows_version_is_self_contained()
  {
    QVERIFY(read("docs/README.md").contains("reversi_windows.zip"));
    QVERIFY(read(".github/workflows/build_game.yaml").contains("keep running without Qt being installed"));
  }

  /// Tests R6.3: The game can be played in a web browser
  void game_can_be_played_in_a_browser()
  {
    QVERIFY(read(".github/workflows/build_game.yaml").contains("build_wasm:"));
    QVERIFY(read("docs/play.md").contains("<iframe src=\"game/reversi.html\""));
  }

  /// Tests R6.4: The game can be played on itch.io
  void game_is_on_itch()
  {
    QVERIFY(read("docs/README.md").contains("https://richelbilderbeek.itch.io/reversi"));
  }

  /// Tests R6.5: Every change to the game is uploaded to itch.io automatically
  void game_is_uploaded_to_itch()
  {
    QVERIFY(read(".github/workflows/release_itch.yaml").contains("workflow_run:"));
    QVERIFY(read(".github/workflows/release_itch.yaml").contains("butler push"));
  }

  /// Tests R6.6: The game can be downloaded as a Debian package
  void game_is_a_debian_package()
  {
    QVERIFY(read("docs/README.md").contains("https://richelbilderbeek.github.io/reversi/reversi.deb"));
    QVERIFY(read("debian/control").contains("Package: reversi"));
    QVERIFY(read(".github/workflows/create_zensical_website.yaml").contains("name: reversi_debian"));
  }

  /// Tests R7.1: A CI script checks that the game builds and that its tests pass
  void ci_builds_and_tests()
  {
    QVERIFY(read(".github/workflows/check_build.yaml").contains("qmake6 reversi.pro"));
    QVERIFY(read(".github/workflows/check_build.yaml").contains("./reversi_test"));
  }

  /// Tests R7.2: A CI script checks that the code coverage is 100%
  void ci_checks_coverage()
  {
    QVERIFY(read(".github/workflows/check_build.yaml").contains("Measure code coverage, fail if below 100%"));
  }

  /// Tests R7.3: A CI script checks that the desktop versions start and keep running
  void ci_starts_the_desktop_versions()
  {
    QCOMPARE(read(".github/workflows/build_game.yaml").count("The game must start and keep running"), 2);
  }

  /// Tests R7.4: A CI script checks that the browser version works, by playing it in a browser
  void ci_plays_the_browser_version()
  {
    QVERIFY(read(".github/workflows/build_game.yaml").contains("python scripts/test_play_page.py"));
  }

  /// Tests R7.5: A CI script checks the style of all Markdown files
  void ci_checks_markdown()
  {
    QVERIFY(read(".github/workflows/check_markdown.yaml").contains("markdownlint"));
  }

  /// Tests R7.6: A CI script checks the spelling of all Markdown files
  void ci_checks_spelling()
  {
    QVERIFY(read(".github/workflows/check_spelling.yaml").contains("pyspelling"));
  }

  /// Tests R7.7: A CI script checks for broken links
  void ci_checks_links()
  {
    QVERIFY(read(".github/workflows/check_links.yaml").contains("link-check"));
  }

  /// Tests R7.8: A CI script checks that the Debian package installs, runs and uninstalls
  void ci_checks_the_debian_package()
  {
    const QString script{read(".github/workflows/build_game.yaml")};
    for (const QString text: { "\"debian:13\"", "\"ubuntu:24.04\"", "The package must install",
      "The installed game must run on a screen", "The package must uninstall" })
    {
      QVERIFY2(script.contains(text), qPrintable(text));
    }
  }

  /// Tests R7.9: The game's code coverage is displayed as a badge in the root `README.md` file
  void readme_shows_code_coverage_badge()
  {
    const QString readme{read("README.md")};
    QVERIFY(readme.contains("codecov.io/gh/richelbilderbeek/"));
    QVERIFY(readme.contains("badge.svg"));
  }

  /// Tests R8.1: There is a Zensical website about the game, that is updated by a CI script
  void website_is_updated_by_ci()
  {
    QVERIFY(read(".github/workflows/create_zensical_website.yaml").contains("zensical build"));
    QVERIFY(read(".github/workflows/create_zensical_website.yaml").contains("actions/deploy-pages"));
  }

  /// Tests R8.2: The 'Play' page has the game, playable in the browser
  void play_page_has_the_game()
  {
    QVERIFY(read("zensical.toml").contains("\"play.md\""));
    QVERIFY(read("docs/play.md").contains("<iframe"));
  }

  /// Tests R8.3: The 'Devlog' page has the posts of the devlog on itch.io, newest first
  void devlog_is_newest_first()
  {
    const QStringList dates{find_all(read("docs/devlog.md"), R"(^(\d{4}-\d{2}-\d{2})\. )")};
    QVERIFY(!dates.isEmpty());
    QVERIFY(std::is_sorted(dates.rbegin(), dates.rend()));
  }

  /// Tests R8.4: The visitors of each page are counted with GoatCounter, without using cookies
  void visitors_are_counted()
  {
    QVERIFY(read("zensical.toml").contains("javascripts/goatcounter.js"));
    QVERIFY(read("docs/javascripts/goatcounter.js").contains("goatcounter.com"));
  }

  /// Tests R8.5: The 'Screenshots' page shows screenshots of new features in later releases
  void screenshots_page_shows_new_features()
  {
    QVERIFY(read("zensical.toml").contains("{ \"Screenshots\" = \"screenshots.md\" }"));
    const QString page{read("docs/screenshots.md")};
    const QStringList versions{find_all(page, R"(^## (Next version|Version \d+\.\d+)$)")};
    QVERIFY(versions.size() > 1);
    // Each version says what is new and shows it
    for (const QString& section: page.split("\n## ").mid(1))
    {
      QVERIFY2(section.contains("\nNew: "), qPrintable(section));
      const QStringList pictures{find_all(section, R"(!\[[^\]]+\]\(([^)]+)\))")};
      QVERIFY2(!pictures.isEmpty(), qPrintable(section));
      for (const QString& picture: pictures) QVERIFY(!read_bytes("docs/" + picture).isEmpty());
    }
  }

  /// Tests R8.6: The website matches the theme of the game and uses in-game sprites
  void website_uses_in_game_sprites()
  {
    QVERIFY(read("zensical.toml").contains("\"stylesheets/reversi.css\""));
    const QString style{read("docs/stylesheets/reversi.css")};
    // The icon is shown in 'About'
    QVERIFY(style.contains("../reversi_icon.png"));
    QCOMPARE(read_bytes("docs/reversi_icon.png"), read_bytes("ReversiIcon.png"));
    QVERIFY(read("qtreversiwindow.cpp").contains(":/images/ReversiIcon.png"));
    // The green of the window and the colors of the players
    QVERIFY(read("qtreversiwindow.cpp").contains("rgb(0, 96, 0)"));
    for (const QString color: { "rgb(0 96 0)", "#ff0000", "#0000ff", "#202020", "#404040" }) QVERIFY2(style.contains(color), qPrintable(color));
  }
};

QTEST_MAIN(reversi_test)
#include "reversi_test.moc"
