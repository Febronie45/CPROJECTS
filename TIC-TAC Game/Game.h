#ifndef GAME_H
#define GAME_H
extern char board[3][3];
void resetBoard();
void displayBoard();
bool checkWinner();
bool checkDraw();
#endif
