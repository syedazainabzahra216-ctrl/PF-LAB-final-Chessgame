#include "chess_logic.h"

#include <cstdlib>

char gBoard[BOARD_SIZE][BOARD_SIZE];
int gTurn = WHITE;
int gHistoryCount = 0;
std::string gHistoryText[MAX_HISTORY];
int gHistFromR[MAX_HISTORY];
int gHistFromF[MAX_HISTORY];
int gHistToR[MAX_HISTORY];
int gHistToF[MAX_HISTORY];

char gUndoBoards[MAX_HISTORY][64];
int gUndoTurn[MAX_HISTORY];

char toLowerChar(char c) {
  if (c >= 'A' && c <= 'Z') {
    return char(c + 32);
  }
  return c;
}

int absInt(int x) {
  if (x < 0) return -x;
  return x;
}

bool isInsideBoard(int r, int f) {
  return r >= 0 && r < BOARD_SIZE && f >= 0 && f < BOARD_SIZE;
}

int getPieceColor(char piece) {
  if (piece >= 'A' && piece <= 'Z') return WHITE;
  if (piece >= 'a' && piece <= 'z') return BLACK;
  return -1;
}

std::string squareToText(int r, int f) {
  if (!isInsideBoard(r, f)) return "-";
  std::string text = "  ";
  text[0] = char('a' + f);
  text[1] = char('8' - r);
  return text;
}

void copyBoard(const char src[BOARD_SIZE][BOARD_SIZE], char dst[BOARD_SIZE][BOARD_SIZE]) {
  for (int r = 0; r < BOARD_SIZE; ++r) {
    for (int f = 0; f < BOARD_SIZE; ++f) {
      dst[r][f] = src[r][f];
    }
  }
}

void initGame() {
  for (int r = 0; r < BOARD_SIZE; ++r) {
    for (int f = 0; f < BOARD_SIZE; ++f) {
      gBoard[r][f] = '.';
    }
  }

  const char blackRank[8] = {'r', 'n', 'b', 'q', 'k', 'b', 'n', 'r'};
  const char whiteRank[8] = {'R', 'N', 'B', 'Q', 'K', 'B', 'N', 'R'};

  for (int f = 0; f < BOARD_SIZE; ++f) {
    gBoard[0][f] = blackRank[f];
    gBoard[1][f] = 'p';
    gBoard[6][f] = 'P';
    gBoard[7][f] = whiteRank[f];
  }

  gTurn = WHITE;
  gHistoryCount = 0;
}

int findKingRow(const char board[BOARD_SIZE][BOARD_SIZE], int color) {
  char kingChar = 'k';
  if (color == WHITE) {
    kingChar = 'K';
  }
  for (int r = 0; r < BOARD_SIZE; ++r) {
    for (int f = 0; f < BOARD_SIZE; ++f) {
      if (board[r][f] == kingChar) return r;
    }
  }
  return -1;
}

int findKingCol(const char board[BOARD_SIZE][BOARD_SIZE], int color) {
  char kingChar = 'k';
  if (color == WHITE) {
    kingChar = 'K';
  }
  for (int r = 0; r < BOARD_SIZE; ++r) {
    for (int f = 0; f < BOARD_SIZE; ++f) {
      if (board[r][f] == kingChar) return f;
    }
  }
  return -1;
}

bool isPathClear(const char board[BOARD_SIZE][BOARD_SIZE], int fr, int ff, int tr, int tf) {
  int stepR = 0;
  if (tr > fr) stepR = 1;
  else if (tr < fr) stepR = -1;

  int stepF = 0;
  if (tf > ff) stepF = 1;
  else if (tf < ff) stepF = -1;

  int r = fr + stepR;
  int f = ff + stepF;
  while (r != tr || f != tf) {
    if (board[r][f] != '.') return false;
    r = r + stepR;
    f = f + stepF;
  }
  return true;
}

bool canPieceReach(const char board[BOARD_SIZE][BOARD_SIZE], int fr, int ff, int tr, int tf) {
  if (!isInsideBoard(fr, ff) || !isInsideBoard(tr, tf)) return false;
  if (fr == tr && ff == tf) return false;

  char piece = board[fr][ff];
  if (piece == '.') return false;

  int color = getPieceColor(piece);
  if (getPieceColor(board[tr][tf]) == color) return false;

  char type = toLowerChar(piece);
  int dr = absInt(tr - fr);
  int df = absInt(tf - ff);

  if (type == 'p') {
    int dir = 1;
    int startRow = 1;
    if (color == WHITE) {
      dir = -1;
      startRow = 6;
    }

    if (tf == ff && tr == fr + dir && board[tr][tf] == '.') {
      return true;
    }
    if (tf == ff && fr == startRow && tr == fr + 2 * dir &&
        board[fr + dir][ff] == '.' && board[tr][tf] == '.') {
      return true;
    }
    if (df == 1 && tr == fr + dir && board[tr][tf] != '.' && getPieceColor(board[tr][tf]) != color) {
      return true;
    }
    return false;
  }

  if (type == 'n') {
    if ((dr == 2 && df == 1) || (dr == 1 && df == 2)) return true;
    return false;
  }

  if (type == 'b') {
    if (dr == df && isPathClear(board, fr, ff, tr, tf)) return true;
    return false;
  }

  if (type == 'r') {
    if ((fr == tr || ff == tf) && isPathClear(board, fr, ff, tr, tf)) return true;
    return false;
  }

  if (type == 'q') {
    if ((fr == tr || ff == tf || dr == df) && isPathClear(board, fr, ff, tr, tf)) return true;
    return false;
  }

  if (type == 'k') {
    if (dr <= 1 && df <= 1) return true;
    return false;
  }

  return false;
}

bool isSquareAttacked(const char board[BOARD_SIZE][BOARD_SIZE], int targetR, int targetF, int byColor) {
  for (int r = 0; r < BOARD_SIZE; ++r) {
    for (int f = 0; f < BOARD_SIZE; ++f) {
      if (getPieceColor(board[r][f]) == byColor) {
        if (canPieceReach(board, r, f, targetR, targetF)) {
          return true;
        }
      }
    }
  }
  return false;
}

bool isInCheck(const char board[BOARD_SIZE][BOARD_SIZE], int color) {
  int kr = findKingRow(board, color);
  int kf = findKingCol(board, color);
  if (kr == -1 || kf == -1) return false;

  int enemy = WHITE;
  if (color == WHITE) {
    enemy = BLACK;
  }
  return isSquareAttacked(board, kr, kf, enemy);
}

void applyMoveOnBoard(char board[BOARD_SIZE][BOARD_SIZE], int fr, int ff, int tr, int tf) {
  char piece = board[fr][ff];
  board[fr][ff] = '.';
  if (piece == 'P' && tr == 0) piece = 'Q';
  if (piece == 'p' && tr == 7) piece = 'q';
  board[tr][tf] = piece;
}

int getLegalMoves(
    const char board[BOARD_SIZE][BOARD_SIZE],
    int turn,
    int outFromR[MAX_MOVES],
    int outFromF[MAX_MOVES],
    int outToR[MAX_MOVES],
    int outToF[MAX_MOVES]) {
  int count = 0;

  for (int fr = 0; fr < BOARD_SIZE; ++fr) {
    for (int ff = 0; ff < BOARD_SIZE; ++ff) {
      if (getPieceColor(board[fr][ff]) != turn) continue;

      for (int tr = 0; tr < BOARD_SIZE; ++tr) {
        for (int tf = 0; tf < BOARD_SIZE; ++tf) {
          if (!canPieceReach(board, fr, ff, tr, tf)) continue;

          char tempBoard[BOARD_SIZE][BOARD_SIZE];
          copyBoard(board, tempBoard);
          applyMoveOnBoard(tempBoard, fr, ff, tr, tf);

          if (!isInCheck(tempBoard, turn) && count < MAX_MOVES) {
            outFromR[count] = fr;
            outFromF[count] = ff;
            outToR[count] = tr;
            outToF[count] = tf;
            count++;
          }
        }
      }
    }
  }
  return count;
}

int getMovesForSquare(int r, int f, int outToR[MAX_MOVES], int outToF[MAX_MOVES]) {
  int allFR[MAX_MOVES], allFF[MAX_MOVES], allTR[MAX_MOVES], allTF[MAX_MOVES];
  int total = getLegalMoves(gBoard, gTurn, allFR, allFF, allTR, allTF);

  int count = 0;
  for (int i = 0; i < total; ++i) {
    if (allFR[i] == r && allFF[i] == f) {
      outToR[count] = allTR[i];
      outToF[count] = allTF[i];
      count++;
    }
  }
  return count;
}

bool makeMove(int fromR, int fromF, int toR, int toF) {
  int allFR[MAX_MOVES], allFF[MAX_MOVES], allTR[MAX_MOVES], allTF[MAX_MOVES];
  int total = getLegalMoves(gBoard, gTurn, allFR, allFF, allTR, allTF);

  bool found = false;
  for (int i = 0; i < total; ++i) {
    if (allFR[i] == fromR && allFF[i] == fromF && allTR[i] == toR && allTF[i] == toF) {
      found = true;
      break;
    }
  }
  if (!found) return false;

  if (gHistoryCount < MAX_HISTORY) {
    int idx = gHistoryCount;
    for (int r = 0; r < BOARD_SIZE; ++r) {
      for (int f = 0; f < BOARD_SIZE; ++f) {
        gUndoBoards[idx][r * BOARD_SIZE + f] = gBoard[r][f];
      }
    }
    gUndoTurn[idx] = gTurn;
    gHistFromR[idx] = fromR;
    gHistFromF[idx] = fromF;
    gHistToR[idx] = toR;
    gHistToF[idx] = toF;
    gHistoryText[idx] = squareToText(fromR, fromF) + " -> " + squareToText(toR, toF);
    gHistoryCount++;
  }

  applyMoveOnBoard(gBoard, fromR, fromF, toR, toF);
  if (gTurn == WHITE) {
    gTurn = BLACK;
  } else {
    gTurn = WHITE;
  }
  return true;
}

bool undoMove() {
  if (gHistoryCount <= 0) return false;
  gHistoryCount--;
  int idx = gHistoryCount;

  for (int r = 0; r < BOARD_SIZE; ++r) {
    for (int f = 0; f < BOARD_SIZE; ++f) {
      gBoard[r][f] = gUndoBoards[idx][r * BOARD_SIZE + f];
    }
  }
  gTurn = gUndoTurn[idx];
  return true;
}

int getGameStatus() {
  int fr[MAX_MOVES], ff[MAX_MOVES], tr[MAX_MOVES], tf[MAX_MOVES];
  int legalCount = getLegalMoves(gBoard, gTurn, fr, ff, tr, tf);
  if (legalCount > 0) return STATUS_ONGOING;

  if (gTurn == WHITE) return STATUS_BLACK_WINS;
  return STATUS_WHITE_WINS;
}

int getPiecePoints(char piece) {
  char lower = toLowerChar(piece);
  switch (lower) {
    case 'p': return 1;
    case 'n': return 3;
    case 'b': return 3;
    case 'r': return 5;
    case 'q': return 9;
    default:  return 0;
  }
}

// The computer gets all legal moves and chooses one at random.
// This is a simple beginner-level opponent, not a chess strategy engine.
bool findComputerMove(int bestMove[4]) {
  int fromRows[MAX_MOVES];
  int fromCols[MAX_MOVES];
  int toRows[MAX_MOVES];
  int toCols[MAX_MOVES];

  int totalMoves = getLegalMoves(
      gBoard, gTurn, fromRows, fromCols, toRows, toCols);

  // If there are no legal moves, the computer cannot move.
  if (totalMoves == 0) {
    return false;
  }

  // Choose one move from the list of legal moves.
  int chosenMove = std::rand() % totalMoves;

  bestMove[0] = fromRows[chosenMove];
  bestMove[1] = fromCols[chosenMove];
  bestMove[2] = toRows[chosenMove];
  bestMove[3] = toCols[chosenMove];

  return true;
}
