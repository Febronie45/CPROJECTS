
#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <cctype>
#include <conio.h>
#include <windows.h>

using namespace std;

// Function to position the cursor
void gotoxy(int x, int y)
{
    COORD position;
    position.X = x;
    position.Y = y;

    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE),
                             position);
}
// Hide the blinking console cursor
void hideCursor()
{
    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);

    CONSOLE_CURSOR_INFO cursorInfo;

    cursorInfo.dwSize = 1;
    cursorInfo.bVisible = FALSE;

    SetConsoleCursorInfo(console, &cursorInfo);
}

// Check whether a word contains letters only
bool validWord(string word)
{
    if (word.empty())
        return false;

    for (int i = 0; i < word.length(); i++)
    {
        if (!isalpha((unsigned char)word[i]))
            return false;
    }

    return true;
}

// Display the hangman in one fixed position
void displayHangman(int wrong)
{
    gotoxy(0, 3);

    cout << " +---+       \n";
    cout << " |   |       \n";

    if (wrong >= 1)
        cout << " O   |       \n";
    else
        cout << "     |       \n";

    if (wrong >= 4)
        cout << "/|\\  |       \n";
    else if (wrong >= 3)
        cout << "/|   |       \n";
    else if (wrong >= 2)
        cout << " |   |       \n";
    else
        cout << "     |       \n";

    if (wrong >= 6)
        cout << "/ \\  |       \n";
    else if (wrong >= 5)
        cout << "/    |       \n";
    else
        cout << "     |       \n";

    cout << "=========\n";
}

// Display the hidden word
void displayWord(string word, string guessed)
{
    gotoxy(0, 11);

    cout << "Word: ";

    for (int i = 0; i < word.length(); i++)
    {
        if (guessed.find(word[i]) != string::npos)
            cout << word[i] << " ";
        else
            cout << "_ ";
    }

    cout << "                    ";
}

// Display all letters guessed so far
void displayGuessed(string guessed)
{
    gotoxy(0, 14);

    cout << "Letters guessed: ";

    for (int i = 0; i < guessed.length(); i++)
    {
        cout << guessed[i] << " ";
    }

    cout << "                    ";
}

// Check whether the player has won
bool checkWin(string word, string guessed)
{
    for (int i = 0; i < word.length(); i++)
    {
        if (guessed.find(word[i]) == string::npos)
            return false;
    }

    return true;
}

// Main game function
void playGame(string word)
{
    string guessed = "";

    int attempts = 6;
    int wrong = 0;

    int timeLimit = 180;
    int remainingTime = 180;

    bool won = false;

    time_t startTime = time(0);

    // Display game heading
    gotoxy(0, 0);
    cout << "========== HANGMAN GAME ==========";

    gotoxy(0, 1);
    cout << "Guess the word before time runs out!";

    // Display initial game information
    displayHangman(wrong);
    displayWord(word, guessed);
    displayGuessed(guessed);

    gotoxy(0, 12);
    cout << "Attempts remaining: " << attempts;

    gotoxy(0, 13);
    cout << "Time remaining: 180 seconds";

    gotoxy(0, 16);
    cout << "Enter a letter: ";

    while (attempts > 0 && remainingTime > 0)
    {
        // Update the timer
        remainingTime = timeLimit -
                        (int)difftime(time(0), startTime);

        if (remainingTime < 0)
            remainingTime = 0;

        gotoxy(0, 13);
        cout << "Time remaining: " << remainingTime
             << " seconds       ";

        // Check whether a key has been pressed
        if (_kbhit())
        {
            int key = _getch();

            // Ignore special keyboard keys
            if (key == 0 || key == 224)
            {
                _getch();
                continue;
            }

            // Ignore numbers and symbols
            if (!isalpha((unsigned char)key))
                continue;

            char letter = tolower((unsigned char)key);

            // Check for repeated letters
            if (guessed.find(letter) != string::npos)
            {
                gotoxy(0, 18);
                cout << "You already guessed that letter!";

                Sleep(700);

                gotoxy(0, 18);
                cout << "                                ";

                continue;
            }

            // Add the new letter
            guessed += letter;

            // Display all guessed letters
            displayGuessed(guessed);

            // Show the latest accepted letter
            gotoxy(16, 16);
            cout << letter;

            // Check whether the letter is correct
            if (word.find(letter) != string::npos)
            {
                gotoxy(0, 18);
                cout << "Correct guess!                 ";
            }
            else
            {
                attempts--;
                wrong++;

                displayHangman(wrong);

                gotoxy(0, 18);
                cout << "Wrong guess!                  ";
            }

            // Update the word
            displayWord(word, guessed);

            // Update attempts
            gotoxy(0, 12);
            cout << "Attempts remaining: "
                 << attempts << "       ";

            // Check if the player has won
            if (checkWin(word, guessed))
            {
                won = true;
                break;
            }

            // Clear the latest-letter display
            gotoxy(16, 16);
            cout << " ";
        }

        // Reduce CPU usage
        Sleep(50);
    }

    // Display final result
    gotoxy(0, 20);

    if (won)
    {
        cout << "CONGRATULATIONS! YOU WON!";
    }
    else if (attempts == 0)
    {
        displayHangman(6);
        gotoxy(0, 20);
        cout << "GAME OVER! YOU LOST!";
    }
    else
    {
        cout << "TIME IS OVER!";
    }

    gotoxy(0, 21);
    cout << "The correct word was: " << word;
}

// Read only valid game-mode choices
int getGameMode()
{
    int mode;

    while (true)
    {
        int key = _getch();

        // Ignore special keys
        if (key == 0 || key == 224)
        {
            _getch();
            continue;
        }

        // Accept only 1 or 2
        if (key == '1' || key == '2')
        {
            cout << (char)key << endl;

            mode = key - '0';

            return mode;
        }
    }
}

// Read only y or n for replay
char getReplayChoice()
{
    while (true)
    {
        int key = _getch();

        if (key == 0 || key == 224)
        {
            _getch();
            continue;
        }

        key = tolower((unsigned char)key);

        if (key == 'y' || key == 'n')
        {
            cout << (char)key << endl;
            return (char)key;
        }
    }
}

int main()
{
    // Add your own words here
    string words[] = {
        "computer",
        "programming",
        "school",
        "keyboard",
        "internet",
        "Rwanda",
        "software",
        "engineering",
        "database",
        "technology"
    };

    int totalWords = 10;

    srand(time(0));

    int mode;
    char playAgain;

    do
    {
        system("cls");

        cout << "========================\n";
        cout << "      HANGMAN GAME      \n";
        cout << "========================\n";

        cout << "\nChoose Game Mode:\n";
        cout << "1. Player vs Computer\n";
        cout << "2. Player vs Player\n";

        cout << "\nEnter your choice: ";

        // Accept only 1 or 2
        mode = getGameMode();

        string word = "";

        if (mode == 1)
        {
            // Computer selects a random word
            word = words[rand() % totalWords];

            cout << "\nPlayer vs Computer selected!\n";
        }
        else if (mode == 2)
        {
            // Player 1 enters a secret word
            while (true)
            {
                cout << "\nPlayer 1, enter a secret word: ";
                cin >> word;

                // Convert the word to lowercase
                for (int i = 0; i < word.length(); i++)
                {
                    word[i] = tolower((unsigned char)word[i]);
                }

                if (validWord(word))
                    break;

                cout << "Invalid word! Use letters only.\n";
            }

            cout << "\nGive the keyboard to Player 2.\n";
            cout << "Press ENTER to start the game.";

            cin.ignore(10000, '\n');
            cin.get();
        }

        // Clear the previous screen
        system("cls");
        hideCursor();

        // Start the game
        playGame(word);

        cout << "\n\nDo you want to play again? (y/n): ";

        playAgain = getReplayChoice();

    } while (playAgain == 'y');

    cout << "\nThanks for playing!\n";

    return 0;
}

