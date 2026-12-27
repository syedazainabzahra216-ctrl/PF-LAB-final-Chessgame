#pragma once

#include <string>

const int BOARD_SIZE = 8;
const int WHITE = 0;
const int BLACK = 1;

const int MAX_MOVES = 256;
const int MAX_HISTORY = 512;

const int MODE_VS_COMPUTER = 0;
const int MODE_TWO_PLAYER = 1;

const int STATUS_ONGOING = 0;
const int STATUS_WHITE_WINS = 1;
const int STATUS_BLACK_WINS = 2;

extern char gBoard[BOARD_SIZE][BOARD_SIZE];
extern int gTurn;
extern int gHistoryCount;
extern std::string gHistoryText[MAX_HISTORY];
extern int gHistFromR[MAX_HISTORY];
extern int gHistFromF[MAX_HISTORY];
extern int gHistToR[MAX_HISTORY];
extern int gHistToF[MAX_HISTORY];

void initGame();
char toLowerChar(char c);
int absInt(int x);
bool isInsideBoard(int r, int f);
int getPieceColor(char piece);
std::string squareToText(int r, int f);

void copyBoard(const char src[BOARD_SIZE][BOARD_SIZE], char dst[BOARD_SIZE][BOARD_SIZE]);
int findKingRow(const char board[BOARD_SIZE][BOARD_SIZE], int color);
int findKingCol(const char board[BOARD_SIZE][BOARD_SIZE], int color);
bool isPathClear(const char board[BOARD_SIZE][BOARD_SIZE], int fr, int ff, int tr, int tf);
bool canPieceReach(const char board[BOARD_SIZE][BOARD_SIZE], int fr, int ff, int tr, int tf);
bool isSquareAttacked(const char board[BOARD_SIZE][BOARD_SIZE], int targetR, int targetF, int byColor);
bool isInCheck(const char board[BOARD_SIZE][BOARD_SIZE], int color);

int getLegalMoves(
    const char board[BOARD_SIZE][BOARD_SIZE],
    int turn,
    int outFromR[MAX_MOVES],
    int outFromF[MAX_MOVES],
    int outToR[MAX_MOVES],
    int outToF[MAX_MOVES]);

int getMovesForSquare(int r, int f, int outToR[MAX_MOVES], int outToF[MAX_MOVES]);
bool makeMove(int fromR, int fromF, int toR, int toF);
bool undoMove();
int getGameStatus();

int getPiecePoints(char piece);
bool findComputerMove(int bestMove[4]);
