#include <iostream>
#include <string>
#include <sstream>
#include "Game.h"

using namespace std;

int main() {
    initializeThemes();
    selectCharacters();
    selectStartupTheme();

    char replay = 'Y';
    int xWins = 0, oWins = 0, draws = 0;
    do {
        resetBoard();
        char currentPlayer = playerOneSymbol;
        displayTitle();
        cout << "Player 1: " << playerOneSymbol << "       Player 2: " << playerTwoSymbol << "\n";
        printText("Take turns placing your symbols. Line up three to win. Press T any time to change themes.\n");
        printHighlight("Scoreboard");
        cout << "Player 1 (" << playerOneSymbol << "): " << xWins << "   Player 2 (" << playerTwoSymbol << "): " << oWins << "   Draws: " << draws << "\n";

        bool roundFinished = false;
        while (!roundFinished) {
            displayBoard();
            if (currentPlayer == playerOneSymbol) printHighlight((string("Player 1 (") + playerOneSymbol + "), your turn.").c_str());
            else printHighlight((string("Player 2 (") + playerTwoSymbol + "), your turn.").c_str());
            printText("Choose a position (1-9), or press T to change theme: ");

            string input;
            if (!getline(cin, input)) return 0;
            if (input == "t" || input == "T") {
                openThemeMenu();
                // Theme selection only changes presentation; board and turn remain untouched.
                continue;
            }

            stringstream parser(input);
            int position;
            char extra;
            if (!(parser >> position) || (parser >> extra)) {
                printStatus("Invalid input. Enter a position from 1 to 9, or press T for themes.");
                continue;
            }
            if (position < 1 || position > 9) {
                printStatus("Invalid position. Choose a number from 1 to 9.");
                continue;
            }

            int row = (position - 1) / 3;
            int column = (position - 1) % 3;
            if (board[row][column] == playerOneSymbol || board[row][column] == playerTwoSymbol) {
                printStatus("That position is occupied. Choose another.");
                continue;
            }
            board[row][column] = currentPlayer;

            if (checkWinner()) {
                displayBoard();
                if (currentPlayer == playerOneSymbol) { printStatus("Player 1 wins!"); ++xWins; }
                else { printStatus("Player 2 wins!"); ++oWins; }
                roundFinished = true;
            } else if (checkDraw()) {
                displayBoard();
                printStatus("The game is a draw!");
                ++draws;
                roundFinished = true;
            } else {
                currentPlayer = currentPlayer == 'X' ? 'O' : 'X';
            }
        }

        printHighlight("Scoreboard");
        cout << "Player 1 (" << playerOneSymbol << "): " << xWins << "   Player 2 (" << playerTwoSymbol << "): " << oWins << "   Draws: " << draws << "\n";
        string answer;
        while (true) {
            cout << "\nDo you want to play again? (Y/N): ";
            if (!getline(cin, answer)) return 0;
            if (answer == "Y" || answer == "y" || answer == "N" || answer == "n") break;
            printStatus("Please enter Y or N.");
        }
        replay = answer[0];
    } while (replay == 'Y' || replay == 'y');

    printStatus("Thank you for playing XO!");
    return 0;
}
