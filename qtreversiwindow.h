#ifndef QTREVERSIWINDOW_H
#define QTREVERSIWINDOW_H

#include <QWidget>

class QComboBox;
class QLabel;
class QPushButton;
class QtReversiBoard;

/// The window of the game: the board, below a text that shows
/// whose turn it is and the score, and above the buttons
class QtReversiWindow : public QWidget
{
  Q_OBJECT

public:
  explicit QtReversiWindow(QWidget * parent = nullptr);

  static QString get_version();

private:
  QtReversiBoard * m_board;
  QLabel * m_status;
  QPushButton * m_button_pass;
  QPushButton * m_button_undo;
  QComboBox * m_size;

  void show_about();
  void show_status();
  void start();
};

#endif // QTREVERSIWINDOW_H
