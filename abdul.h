#ifndef ABDUL_H
#define ABDUL_H
#include <iostream>
#include <fstream>
#include <cmath>
#include <string>
#include <cctype>
using namespace std;
extern char board[8][8]; // used extern so it can be used in other files without much complications
void initializeBoard(); // values in board
void printBoard(); // printing the board with formatting
void saveGame(bool* turn); // saving the game by writing to file including turn
void loadGame(bool* turn); // loading previously saved game including turn
bool isPathClear(int startRow, int startCol, int endRow, int endCol); // checks if there's anything in the path between current and target square
void movePiece(char* src, char* dest); // function using pointers for moving pieces
#endif