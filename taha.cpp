#include "taha.h"
#include "abdul.h"
#include <fstream>
#include <cstdlib>
#include <cctype> // for toupper
#include <cmath>  // for abs
// Example: your isValidMove function
bool isValidMove(int sRow, int sCol, int dRow, int dCol, bool isWhiteTurn) {
    // 1. Check Bounds. basically it checks the boundary wether the input entered in in bound to the chess board and returns and an  invalid statement if the number entered is out of bound 
    if (sRow < 0 || sRow > 7 || sCol < 0 || sCol > 7 || 
        dRow < 0 || dRow > 7 || dCol < 0 || dCol > 7) {
        return false;
    }

    char piece = board[sRow][sCol]; //the place where the piece is already placed 
    char target = board[dRow][dCol]; // the place where the piece is going to be 

    // 2. Check if selecting empty space
    if (piece == '-') return false; // if empty space is selected it would return false 

    // 3. Check Turn
    if (isWhiteTurn && (piece >= 'a' && piece <= 'z')) return false; //it would return false statement if uncapitalised letters represent the white becuase the white is represented by capitalised letter whereas the balck is represeneted by uncapitalised one 
    if (!isWhiteTurn && (piece >= 'A' && piece <= 'Z')) return false;

    // 4. Check Friendly Fire
    if (isWhiteTurn && (target >= 'A' && target <= 'Z')) return false; // it checks the fact that if the user is trying to cancel out his own piece instead of its enemy and returns an invalid mvoe statement for it 
    if (!isWhiteTurn && (target >= 'a' && target <= 'z')) return false;

    int rowDiff = abs(dRow - sRow); //row diff is defined how many rows are mvoed 
    int colDiff = abs(dCol - sCol); //row column is defined how many columns are moved 
    char type = toupper(piece); 
    //take the character in piece
    //convert it to uppercase
    // store it into variable type
    // piece logic
    if (type == 'R') {
        if (sRow != dRow && sCol != dCol) return false;  //if rook tried to move diagonally it would redeem as invalid move 
        return isPathClear(sRow, sCol, dRow, dCol);
    }
    if (type == 'B') {
        if (rowDiff != colDiff) return false;       //(4,4) to (1,1) makes sure the bishop runs diagonally as checking the difference between destination col and column is it right now and rows as well
//rowDiff = |1 - 4| = 3
//colDiff = |1 - 4| = 3
//if the difference is same as in the example above , the move is valid as the bishiop can move diagonally 

        return isPathClear(sRow, sCol, dRow, dCol);
    }
    if (type == 'Q') {
        if ((sRow != dRow && sCol != dCol) && (rowDiff != colDiff)) return false; //combined both the conditions of rook and bishop for the queen 
        return isPathClear(sRow, sCol, dRow, dCol); //can move diagonally as well can move within the same column and row just like rook
    }
    if (type == 'N') {
        if ((rowDiff == 2 && colDiff == 1) || (rowDiff == 1 && colDiff == 2)) return true; 
        //knight either travels 2 rows or one column or one row and 2 columns so the condition is set like this 
        // row diff refers to how many rows are travelled 
        // col diff refers to how many columns are travelled 
        // we use OR operator to check that any of the condition is true and returns false if the condition fail
        return false;
        //2 rows + 1 column
//OR
//2 columns + 1 row
//rowDiff → steps up/down
//colDiff → steps left/right

    }
    if (type == 'K') {
        if (rowDiff <= 1 && colDiff <= 1) return true;
        return false;
        //king can move in any direction diaginally left right up and down but only in 1 box at a time 
        //row change and column change woud be zero and 1 
        //other wise it would say invalid move  
    }
    if (type == 'P') {
        if (isWhiteTurn) { //Only handle white pawn rules.
            if (sCol == dCol) {  // means it is a vertical move as column didnt change 
                if (board[dRow][dCol] != '-') return false; //Pawn can only move straight if square is empty.
                if (sRow - dRow == 1) return true; //White moves upward (rows decrease) so this condition should be true for white pawn  to make a move 
                if (sRow == 6 && sRow - dRow == 2 && board[5][sCol] == '-') return true; //this ensures 3 things 
                // 1. pawn must be starting at row 6
                // 2. must move 2 rows up
                // 3. squares between the current position and destination should be empty 
            } else if (abs(sCol - dCol) == 1 && sRow - dRow == 1) { //condition for capturing .. can only capture the enemy in diagonal 
                // if the target/ enemy aka the black one is present digonally one box to pawn either left or right it would capture it 
                if (target != '-') return true; 
            }
        } else { //its the logic for black 
            // it litrally has the same logic but in the reverse direciton because the board is upside down for the black one 
            if (sCol == dCol) { 
                if (board[dRow][dCol] != '-') return false; //checks if the block pawn wants to move in is empty of not 
                if (dRow - sRow == 1) return true; // the destination row increases (it was opposite in the white row reffer above) and it moves downwards
                if (sRow == 1 && dRow - sRow == 2 && board[2][sCol] == '-') return true; // this ennsures three things
                //1 . pawn is at starting row
                //2. trying to move exactly 2 rows forward
                //3. and path is not blocked by any of the other pieces 
            } else if (abs(sCol - dCol) == 1 && dRow - sRow == 1) {  // the first statement basically checks  that the pawn moves 1 column left OR right
                if (target != '-') return true; // the second statement checks wether  pawn moves one row forward
                // the if statement checks wether the position at which the pawn is moving diagonally wether a enemey is present or not 
                // if the enemey is present the the opponent is captured by the pawn by moving diaginally 
            }
        }
        return false; // if the either of the conditions arent fulfillied the code returns a false statement returning and printing an invalid statement 
    }
    return false;
}