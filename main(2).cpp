#include "chess_logic.h"
#include "piece_graphics.h"

#include <QApplication>
#include <QFrame>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QListWidget>
#include <QMessageBox>
#include <QPushButton>
#include <QTimer>
#include <QVBoxLayout>
#include <cstdlib>
#include <ctime>

int gMode = MODE_VS_COMPUTER;
bool gGameOver = false;
bool gAiThinking = false;

int gSelectedR = -1;
int gSelectedF = -1;
int gLegalToR[MAX_MOVES];
int gLegalToF[MAX_MOVES];
int gLegalCount = 0;

int gLastFromR = -1;
int gLastFromF = -1;
int gLastToR = -1;
int gLastToF = -1;

QWidget* gWindow = nullptr;
QFrame* gBoardFrame = nullptr;
QPushButton* gSquareButtons[BOARD_SIZE][BOARD_SIZE]{};
QLabel* gStatusLabel = nullptr;
QListWidget* gHistoryList = nullptr;
QPushButton* gModeBtn = nullptr;
QPushButton* gUndoBtn = nullptr;

void refreshUI();
void startNewGame();
void executeMove(int fromR, int fromF, int toR, int toF);

bool isSameSquare(int r1, int f1, int r2, int f2) {
  return r1 != -1 && r1 == r2 && f1 == f2;
}

bool canPlayerSelect(char piece) {
  if (gGameOver || gAiThinking || piece == '.') return false;
  if (getPieceColor(piece) != gTurn) return false;
  if (gMode == MODE_VS_COMPUTER && gTurn == BLACK) return false;
  return true;
}

void refreshUI() {
  QString lightColor = "#F2E8D5";
  QString darkColor = "#7B3F3B";

  int checkKingR = -1;
  int checkKingF = -1;
  if (isInCheck(gBoard, gTurn)) {
    checkKingR = findKingRow(gBoard, gTurn);
    checkKingF = findKingCol(gBoard, gTurn);
  }

  for (int r = 0; r < BOARD_SIZE; ++r) {
    for (int f = 0; f < BOARD_SIZE; ++f) {
      char piece = gBoard[r][f];
      QString bgColor = darkColor;
      if ((r + f) % 2 == 0) {
        bgColor = lightColor;
      }

      if (isSameSquare(r, f, gLastFromR, gLastFromF) || isSameSquare(r, f, gLastToR, gLastToF)) {
        bgColor = "#D99B26";
      }
      if (isSameSquare(r, f, gSelectedR, gSelectedF)) {
        bgColor = "#10B981";
      }
      if (isSameSquare(r, f, checkKingR, checkKingF)) {
        bgColor = "#DC2626";
      }

      bool isLegalDest = false;
      for (int i = 0; i < gLegalCount; ++i) {
        if (gLegalToR[i] == r && gLegalToF[i] == f) {
          isLegalDest = true;
          break;
        }
      }

      gSquareButtons[r][f]->setStyleSheet(
          "QPushButton { background-color: " + bgColor + "; border: none; padding: 0px; border-radius: 0px; }");

      bool isQuietMove = isLegalDest && (piece == '.');
      bool isCaptureMove = isLegalDest && (piece != '.');
      gSquareButtons[r][f]->setIcon(createSquareIcon(piece, isQuietMove, isCaptureMove, 58));
    }
  }

  int status = getGameStatus();
  if (status == STATUS_WHITE_WINS) {
    gStatusLabel->setText("White Wins!");
  } else if (status == STATUS_BLACK_WINS) {
    gStatusLabel->setText("Black Wins!");
  } else if (gAiThinking) {
    gStatusLabel->setText("Computer is thinking...");
  } else {
    QString text = "Black's Turn";
    if (gTurn == WHITE) {
      text = "White's Turn";
    }
    if (checkKingR != -1) {
      text = text + " (CHECK)";
    }
    gStatusLabel->setText(text);
  }

  gHistoryList->clear();
  for (int i = 0; i < gHistoryCount; ++i) {
    QString side = "B: ";
    if (i % 2 == 0) {
      side = "W: ";
    }
    gHistoryList->addItem(QString::number(i + 1) + ". " + side + QString::fromStdString(gHistoryText[i]));
  }
  if (gHistoryCount > 0) {
    gHistoryList->scrollToBottom();
  }

  gUndoBtn->setEnabled(gHistoryCount > 0 && !gAiThinking && !gGameOver);
}

void performAiTurn() {
  if (gGameOver || gMode != MODE_VS_COMPUTER || gTurn != BLACK) {
    gAiThinking = false;
    refreshUI();
    return;
  }

  int bestMove[4];
  bool found = findComputerMove(bestMove);
  gAiThinking = false;
  if (found) {
    executeMove(bestMove[0], bestMove[1], bestMove[2], bestMove[3]);
  } else {
    refreshUI();
  }
}

void executeMove(int fromR, int fromF, int toR, int toF) {
  if (!makeMove(fromR, fromF, toR, toF)) return;

  gSelectedR = -1;
  gSelectedF = -1;
  gLegalCount = 0;
  gLastFromR = fromR;
  gLastFromF = fromF;
  gLastToR = toR;
  gLastToF = toF;

  int status = getGameStatus();
  if (status != STATUS_ONGOING) {
    gGameOver = true;
    refreshUI();
    QString msg = "Black Wins!";
    if (status == STATUS_WHITE_WINS) {
      msg = "White Wins!";
    }
    QMessageBox::information(gWindow, "Game Over", msg);
    return;
  }

  refreshUI();

  if (gMode == MODE_VS_COMPUTER && gTurn == BLACK) {
    gAiThinking = true;
    refreshUI();
    QTimer::singleShot(250, gWindow, performAiTurn);
  }
}

void handleSquareClick(int r, int f) {
  if (gGameOver || gAiThinking) return;

  if (gSelectedR != -1) {
    for (int i = 0; i < gLegalCount; ++i) {
      if (gLegalToR[i] == r && gLegalToF[i] == f) {
        executeMove(gSelectedR, gSelectedF, r, f);
        return;
      }
    }
  }

  if (canPlayerSelect(gBoard[r][f])) {
    if (gSelectedR == r && gSelectedF == f) {
      gSelectedR = -1;
      gSelectedF = -1;
      gLegalCount = 0;
    } else {
      gSelectedR = r;
      gSelectedF = f;
      gLegalCount = getMovesForSquare(r, f, gLegalToR, gLegalToF);
    }
  } else {
    gSelectedR = -1;
    gSelectedF = -1;
    gLegalCount = 0;
  }

  refreshUI();
}

void handleAnySquareClick() {
  for (int r = 0; r < BOARD_SIZE; ++r) {
    for (int f = 0; f < BOARD_SIZE; ++f) {
      if (gSquareButtons[r][f]->underMouse()) {
        handleSquareClick(r, f);
        return;
      }
    }
  }

  QWidget* focused = QApplication::focusWidget();
  for (int r = 0; r < BOARD_SIZE; ++r) {
    for (int f = 0; f < BOARD_SIZE; ++f) {
      if (gSquareButtons[r][f] == focused) {
        handleSquareClick(r, f);
        return;
      }
    }
  }
}

void startNewGame() {
  initGame();
  gGameOver = false;
  gAiThinking = false;
  gSelectedR = -1;
  gSelectedF = -1;
  gLegalCount = 0;
  gLastFromR = -1;
  gLastFromF = -1;
  gLastToR = -1;
  gLastToF = -1;
  refreshUI();
}

void handleUndo() {
  if (gHistoryCount <= 0 || gAiThinking || gGameOver) return;

  if (gMode == MODE_VS_COMPUTER) {
    if (gTurn == WHITE && gHistoryCount >= 2) {
      undoMove();
      undoMove();
    } else {
      return;
    }
  } else {
    undoMove();
  }

  gSelectedR = -1;
  gSelectedF = -1;
  gLegalCount = 0;

  if (gHistoryCount > 0) {
    int idx = gHistoryCount - 1;
    gLastFromR = gHistFromR[idx];
    gLastFromF = gHistFromF[idx];
    gLastToR = gHistToR[idx];
    gLastToF = gHistToF[idx];
  } else {
    gLastFromR = -1;
    gLastFromF = -1;
    gLastToR = -1;
    gLastToF = -1;
  }
  refreshUI();
}

void handleToggleMode() {
  if (gMode == MODE_VS_COMPUTER) {
    gMode = MODE_TWO_PLAYER;
    gModeBtn->setText("Mode: 2-Player");
  } else {
    gMode = MODE_VS_COMPUTER;
    gModeBtn->setText("Mode: vs Computer");
  }
  startNewGame();
}

int main(int argc, char* argv[]) {
  unsigned int seed = (unsigned int)std::time(nullptr);
  std::srand(seed);

  QApplication app(argc, argv);
  app.setStyle("Fusion");

  QWidget mainWindow;
  mainWindow.setWindowTitle("Chesscraft — C++ Chess");
  mainWindow.resize(840, 640);
  mainWindow.setStyleSheet(
      "QWidget { background-color: #141920; color: #F1F5F9; font-family: Arial, sans-serif; }"
      "QPushButton { background-color: #222B36; color: #E2E8F0; border: 1px solid #334155; padding: 6px 12px; font-weight: bold; }"
      "QListWidget { background-color: #0F141A; color: #E2E8F0; border: 1px solid #334155; padding: 4px; }");
  gWindow = &mainWindow;

  QVBoxLayout* root = new QVBoxLayout(&mainWindow);
  root->setContentsMargins(14, 12, 14, 14);
  root->setSpacing(10);

  QHBoxLayout* headerLayout = new QHBoxLayout();
  QLabel* brand = new QLabel("Chesscraft", &mainWindow);
  brand->setStyleSheet("font-size: 20px; font-weight: bold;");
  headerLayout->addWidget(brand);
  headerLayout->addStretch(1);

  gModeBtn = new QPushButton("Mode: vs Computer", &mainWindow);
  QPushButton* newGameBtn = new QPushButton("New Game", &mainWindow);
  newGameBtn->setStyleSheet("background-color: #D97706; color: #FFFFFF; border: none;");

  headerLayout->addWidget(gModeBtn);
  headerLayout->addWidget(newGameBtn);
  root->addLayout(headerLayout);

  gStatusLabel = new QLabel("White's Turn", &mainWindow);
  gStatusLabel->setStyleSheet("font-size: 14px; font-weight: bold;");
  root->addWidget(gStatusLabel);

  QHBoxLayout* arena = new QHBoxLayout();
  arena->setSpacing(14);
  root->addLayout(arena, 1);

  gBoardFrame = new QFrame(&mainWindow);
  gBoardFrame->setStyleSheet("background-color: #231716; border: 2px solid #4A2C2A;");
  QGridLayout* grid = new QGridLayout(gBoardFrame);
  grid->setContentsMargins(8, 8, 8, 8);
  grid->setSpacing(0);

  for (int r = 0; r < BOARD_SIZE; ++r) {
    QLabel* rankLabel = new QLabel(QString::number(8 - r), gBoardFrame);
    rankLabel->setAlignment(Qt::AlignCenter);
    rankLabel->setFixedWidth(18);
    rankLabel->setStyleSheet("border: none; font-weight: bold;");
    grid->addWidget(rankLabel, r, 0);

    for (int f = 0; f < BOARD_SIZE; ++f) {
      QPushButton* sqBtn = new QPushButton(gBoardFrame);
      sqBtn->setFixedSize(64, 64);
      sqBtn->setIconSize(QSize(58, 58));
      gSquareButtons[r][f] = sqBtn;
      grid->addWidget(sqBtn, r, f + 1);

      QObject::connect(sqBtn, &QPushButton::clicked, handleAnySquareClick);
    }
  }

  for (int f = 0; f < BOARD_SIZE; ++f) {
    QLabel* fileLabel = new QLabel(QString(QChar('a' + f)), gBoardFrame);
    fileLabel->setAlignment(Qt::AlignCenter);
    fileLabel->setFixedHeight(18);
    fileLabel->setStyleSheet("border: none; font-weight: bold;");
    grid->addWidget(fileLabel, BOARD_SIZE, f + 1);
  }
  arena->addWidget(gBoardFrame, 0, Qt::AlignCenter);

  QVBoxLayout* sideLayout = new QVBoxLayout();
  sideLayout->setSpacing(8);

  QLabel* historyTitle = new QLabel("Move History", &mainWindow);
  historyTitle->setStyleSheet("font-size: 14px; font-weight: bold;");
  sideLayout->addWidget(historyTitle);

  gHistoryList = new QListWidget(&mainWindow);
  gHistoryList->setMinimumWidth(210);
  sideLayout->addWidget(gHistoryList, 1);

  gUndoBtn = new QPushButton("Undo Move", &mainWindow);
  sideLayout->addWidget(gUndoBtn);

  arena->addLayout(sideLayout, 1);

  QObject::connect(gModeBtn, &QPushButton::clicked, handleToggleMode);
  QObject::connect(newGameBtn, &QPushButton::clicked, startNewGame);
  QObject::connect(gUndoBtn, &QPushButton::clicked, handleUndo);

  startNewGame();
  mainWindow.show();

  return app.exec();
}