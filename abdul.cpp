#include "abdul.h"
char board[8][8]; // our global board variable
void initializeBoard() // initializing board
{
    char tempRow1[8] = {'r', 'n', 'b', 'q', 'k', 'b', 'n', 'r'}; // black first row
    char tempRow2[8] = {'p', 'p', 'p', 'p', 'p', 'p', 'p', 'p'}; // black second row
    char tempRow7[8] = {'P', 'P', 'P', 'P', 'P', 'P', 'P', 'P'}; // white second row
    char tempRow8[8] = {'R', 'N', 'B', 'Q', 'K', 'B', 'N', 'R'}; // white first row
    for (int col = 0; col < 8; col++) // assigning the values to the board now
    {
        board[0][col] = tempRow1[col]; // all pieces in row 1
        board[1][col] = tempRow2[col]; // all pieces in row 2
        board[6][col] = tempRow7[col]; // all pieces in row 7
        board[7][col] = tempRow8[col]; // all pieces in row 8
        for (int row = 2; row < 6; row++) // for empty space in all other rows
        {
            board[row][col] = '-'; // - represents empty space
        }
    }
}
void printBoard() // printing the board with appropriate formatting
{
    cout << "\n     A B C D E F G H " << endl; // labelling of columns
    cout << "   -------------------" << endl; // seperation between board and labelling
    for (int i = 0; i < 8; i++) // printing the board row by row 
    {
        cout << i << " |  "; // labelling of rows and seperation 
        for (int j = 0; j < 8; j++) // printing the pieces row by row
        {
            cout << board[i][j] << " "; // first the piece and then space
        }
        cout << " |" << endl; // the board ending after each row
    }
    cout << "   -------------------" << endl; // bottom ending 
}
void saveGame(bool* turn) // saving the game to our file
{
    ofstream file("chess_save.txt"); // prints the board to file
    if (file.is_open()) // safety check if the file can even be opened
    {
        for (int i = 0; i < 8; i++) // loop for each row
        {
            for (int j = 0; j < 8; j++) // loop for each column  
            {
                file << board[i][j] << " "; // printing the piece 
            }
            file << endl;
        }
        file << *turn; // Save the turn state (1 for White, 0 for Black)
        file.close(); // closes the file after writing and saving 
        cout << "Game Saved Successfully!" << endl; // prints confirmation message
    }
    else // in case the file fails to open
    {
        cout << "Error opening file for saving!" << endl; // prints error message 
    }
}
void loadGame(bool* turn) // loads the game from file
{
    ifstream file("chess_save.txt"); // reading from file
    if (file.is_open()) // safety check if the file can even be opened
    {
        for (int i = 0; i < 8; i++) // loop for each row
        {
            for (int j = 0; j < 8; j++) // loop for each column
            {
                file >> board[i][j]; // prints the piece from file to our program
            }
        }
        // Load the turn state if available
        if (!file.eof()) 
        {
            file >> *turn;
        }

        file.close(); // closes the file after reading and printing
        cout << "Game Loaded Successfully!" << endl; // confirmation message
    } 
    else // in case the file does not open
    {
        cout << "No save file found! Starting new game." << endl; // error message
    }
}
bool isPathClear(int startRow, int startCol, int endRow, int endCol) // checks if the path to the entered square is clear
{
    int rowDirection = 0; // 0 for same row
    int colDirection = 0; // 0 for same column
    if (endRow > startRow) 
        rowDirection = 1; // 1 for moving down, if the destination row is greater
    else if (endRow < startRow) 
        rowDirection = -1; // -1 for moving up, if the destination row is smaller
    if (endCol > startCol) 
        colDirection = 1; // 1 for moving right, if the destination column is greater
    else if (endCol < startCol) 
        colDirection = -1; // -1 for moving left, if the destination column is smaller
    int currentRow = startRow + rowDirection; // navigating step by step by moving once
    int currentCol = startCol + colDirection;
    while (currentRow != endRow || currentCol != endCol) // advances till it reaches desired square or faces a piece
    {
        if (board[currentRow][currentCol] != '-') // checks if there's a piece in the way
            return false; // move not valid
        currentRow += rowDirection; // advances row
        currentCol += colDirection; // advances column
    }
    return true; // valid move
}
void movePiece(char* src, char* dest) // using pointers for moving pieces
{
    *dest = *src; // Dereference dest to set it to the value of src
    *src = '-';   // Dereference src to clear the original square
}