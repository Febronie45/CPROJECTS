#include <iostream>
#include"Game.h"
using namespace std;
//main function
int main(){
	char currentPlayer;
	char replay;
	do{
		resetBoard();
		currentPlayer='X';
		cout<<"\n~~~~~TIC-TAC-GAME BEGINS <3~~~~~\n";
		cout<<"Player 1:X\n";
		cout<<"Player 2:O\n";
		
        while (true)
        {
            displayBoard();

            if (currentPlayer == 'X')
                cout << "Player 1 (X)";
            else
                cout << "Player 2 (O)";

            cout << ", choose a position (1-9): ";

            int position;
            cin >> position;

            if (cin.fail())
            {
                cout << "Invalid input! Enter a number.\n";
                cin.clear();
                cin.ignore(1000, '\n');
                continue;
            }

            if (position < 1 || position > 9)
            {
                cout << "Invalid position! Try again.\n";
                continue;
            }

            // Convert position into row and column
            int row = (position - 1) / 3;
            int column = (position - 1) % 3;

            // Check whether the cell is occupied
            if (board[row][column] == 'X' ||
                board[row][column] == 'O')
            {
                cout << "Position occupied! Choose another.\n";
                continue;
            }

            // Place the player's symbol
            board[row][column] = currentPlayer;

            // Check for a winner
            if (checkWinner())
            {
                displayBoard();

                if (currentPlayer == 'X')
                    cout << "Player 1 wins!\n";
                else
                    cout << "Player 2 wins!\n";

                break;
            }

            // Check for a draw
            if (checkDraw())
            {
                displayBoard();
                cout << "The game is a draw!\n";
                break;
            }

            // Change player
            if (currentPlayer == 'X')
                currentPlayer = 'O';
            else
                currentPlayer = 'X';
        }

        cout << "\nDo you want to play again? (Y/N): ";
        cin >> replay;

        while (replay != 'Y' && replay != 'y' &&
               replay != 'N' && replay != 'n')
        {
            cout << "Please enter Y or N: ";
            cin >> replay;
        }

    } while (replay == 'Y' || replay == 'y');

    cout << "\nThank you for playing XO!\n";

    return 0;
}


		
	




