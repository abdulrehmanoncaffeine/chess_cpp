#include "abdul.h"
#include "taha.h"
int main() 
{
    bool isGameRunning = true; // boolean check to see if the game is stil running (user has not quit, or any user has not won)
    bool iswhiteTurn = true; // boolean check to see if the current turn is of white's or black's    
    // 2 column characters and 2 row integers are needed for a single move
    int startrow, endrow; // takes the row integers for the initial and final positions 
    char startchar, endchar; // takes the column characters for the initial and final positions 
    bool *turnPtr = &iswhiteTurn; // turnPtr now holds the memory address of whiteturn. editing *turnPtr will edit whiteturn
    initializeBoard(); // initializes the board to its original format 
    char choice; // variable declaration 
    cout << "Enter l or L to load a saved game or anything else to continue : "; // asking the user
    cin >> choice; // taking choice input 
    if (choice == 'l' || choice == 'L') // if the user decides 'L/l', then 
    {
        loadGame(&iswhiteTurn); // reads the game and turn-pieces from previosuly saved text-file 
    }
    while (isGameRunning) // conditional loop to test if game is still running 
    {
        system("cls");
        cout << "Enter your moves as : 6 (start row) A (start column) 4 (end row) A (end column) " << endl << endl;
        cout << "Enter -1 to Save & Exit anytime to exit " << endl;
        printBoard(); // CLS + new board     
        if (iswhiteTurn) 
            cout << "\nWhite's Turn" << endl << endl; // conditional to test if it's white's turn or black's
        else 
            cout << "\nBlack's Turn" << endl << endl;
        // output statement to guide the user on how to play this game 
        cout << "Enter move : ";
        // reading only the first number
        if (!(cin >> startrow)) // this condition checks if the user has entered a processable number for the chess board. 
        { 
            cout << "\nInvalid input. Please enter a number for the row." << endl;
            cin.clear(); // resetting the flagged error on cin 
            cin.ignore(1000, '\n'); // to cleanse the buffer, either skip the next 1000 lines or until the next line break
            continue; // ignore the remaining loop and start again from printboard()
        }
        // condition to check if the user wants to quit the game, so that the next set of coordinates can be asked
        if (startrow == -1) // IF the user wants to quit, 
        { 
            saveGame(&iswhiteTurn); // save the current board version to a new text-file 
            break; // ends the program completely by breaking the while loop 
        }
        // we now read the remaining coordinates, considering that the starting row of the second coordinates was valid 
        if (!(cin >> startchar >> endrow >> endchar)) 
        { 
            cout << "Invalid coordinates." << endl;
            cin.clear(); // clean the error flagged for cin 
            cin.ignore(1000, '\n'); // cleanse buffer by skipping 1000 lines or until new-line
            continue; // restart loop 
        }
        // convert A/a to 0, or B/b to 1, or C/c to 2 (from 65, 66 and 67) for smooth array indexing 
        int startC = toupper(startchar) - 'A';
        int endC = toupper(endchar) - 'A';
        // function to check if the current coordinates dont violate chess rules (path blocking, diagonals, etc)
        if (isValidMove(startrow, startC, endrow, endC, iswhiteTurn)) 
        {    
            // here we use a global board to check the end destination coordinates. If in case it contains the enemy's King, then it is a winning condition 
            if (toupper(board[endrow][endC]) == 'K') 
            {
                movePiece(&board[startrow][startC], &board[endrow][endC]);  // using pointers to move pieces
                system("cls"); // clears screen
                printBoard(); // prints updated board
                cout << "\n-----------------------------------" << endl;
                // whoever's turn it was wins the game 
                cout << "Game Over! " << (iswhiteTurn ? "White" : "Black") << " wins!" << endl;
                cout << "-----------------------------------" << endl;
                isGameRunning = false; // after someone wins, the game is forced to end 
                system("pause"); // wait for user to read the text before exiting
            }
            movePiece(&board[startrow][startC], &board[endrow][endC]);  // using pointers to move pieces
            // *turnPtr directly accesses the value of whiteturn, and flips its boolean value 
            *turnPtr = !(*turnPtr); 
        } 
        else 
        {
            // In case the move violates game rules, the loop restarts but the turn remains the same
            cout << "\nInvalid Move! Press any key to try again.\n" << endl;
            system("pause");
        }
    }
    return 0;
}