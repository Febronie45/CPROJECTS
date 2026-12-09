#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <cstdlib>
#ifdef _WIN32
#include <windows.h>
#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif
#endif
#include "Game.h"

using namespace std;

char board[3][3];
char playerOneSymbol = 'X';
char playerTwoSymbol = 'O';
namespace {
    Theme themes[6];
    int activeTheme = 0;
    int customColors[6] = {36, 31, 34, 35, 37, 33};
    const int colorValues[8] = {30, 31, 32, 33, 34, 35, 36, 37};
    const char* colorNames[8] = {"Black", "Red", "Green", "Yellow", "Blue", "Purple", "Cyan", "White"};
    bool colorsEnabled = true;

    string color(int code) {
        if (!colorsEnabled) return "";
        stringstream sequence;
        sequence << "\033[" << code << "m";
        return sequence.str();
    }
    string resetColor() { return colorsEnabled ? "\033[0m" : ""; }

    void setupThemes() {
        themes[0].name = "Ocean Blue"; themes[0].boardColor = 36; themes[0].xColor = 94; themes[0].oColor = 96; themes[0].headingColor = 96; themes[0].textColor = 97; themes[0].highlightColor = 94;
        themes[1].name = "Nature Green"; themes[1].boardColor = 32; themes[1].xColor = 92; themes[1].oColor = 96; themes[1].headingColor = 92; themes[1].textColor = 97; themes[1].highlightColor = 93;
        themes[2].name = "Neon Purple"; themes[2].boardColor = 35; themes[2].xColor = 95; themes[2].oColor = 96; themes[2].headingColor = 95; themes[2].textColor = 97; themes[2].highlightColor = 93;
        themes[3].name = "Classic Dark"; themes[3].boardColor = 37; themes[3].xColor = 97; themes[3].oColor = 90; themes[3].headingColor = 97; themes[3].textColor = 37; themes[3].highlightColor = 36;
        themes[4].name = "Sunset"; themes[4].boardColor = 33; themes[4].xColor = 91; themes[4].oColor = 93; themes[4].headingColor = 91; themes[4].textColor = 97; themes[4].highlightColor = 93;
        themes[5].name = "Custom Theme"; themes[5].boardColor = customColors[0]; themes[5].xColor = customColors[1]; themes[5].oColor = customColors[2]; themes[5].headingColor = customColors[3]; themes[5].textColor = customColors[4]; themes[5].highlightColor = customColors[5];
    }

    void applyCustom() {
        themes[5].boardColor = customColors[0]; themes[5].xColor = customColors[1];
        themes[5].oColor = customColors[2]; themes[5].headingColor = customColors[3];
        themes[5].textColor = customColors[4]; themes[5].highlightColor = customColors[5];
    }

    bool readNumber(const string& prompt, int low, int high, int& value) {
        string line;
        while (true) {
            cout << prompt;
            if (!getline(cin, line)) { cin.clear(); line.clear(); }
            stringstream input(line);
            char extra;
            if ((input >> value) && !(input >> extra) && value >= low && value <= high) return true;
            printStatus("Please enter a valid number from the displayed choices.");
        }
    }

    bool yesNo(const string& prompt) {
        string line;
        while (true) {
            cout << prompt;
            if (!getline(cin, line)) { cin.clear(); line.clear(); }
            if (line == "y" || line == "Y") return true;
            if (line == "n" || line == "N") return false;
            printStatus("Please enter Y or N.");
        }
    }

    void loadPreference() {
        ifstream file("theme_config.txt");
        string line;
        int selected, values[6];
        if (!file || !getline(file, line)) return;
        stringstream first(line);
        char extra;
        if (!(first >> selected) || (first >> extra) || selected < 0 || selected > 5) return;
        if (!getline(file, line)) return;
        stringstream second(line);
        for (int i = 0; i < 6; ++i) {
            int option;
            if (!(second >> option) || option < 1 || option > 8) return;
            values[i] = colorValues[option - 1];
        }
        if (second >> extra) return;
        activeTheme = selected;
        for (int i = 0; i < 6; ++i) customColors[i] = values[i];
        setupThemes();
    }

    void savePreference() {
        ofstream file("theme_config.txt", ios::trunc);
        if (!file) { printStatus("Could not save theme_config.txt; the current game is unaffected."); return; }
        file << activeTheme << "\n";
        for (int i = 0; i < 6; ++i) {
            int option = 1;
            for (int j = 0; j < 8; ++j) if (colorValues[j] == customColors[i]) option = j + 1;
            file << option << (i == 5 ? '\n' : ' ');
        }
    }

    void previewTheme(int index) {
        Theme old = themes[activeTheme];
        int oldIndex = activeTheme;
        activeTheme = index;
        cout << "\n"; displayTitle();
        cout << color(themes[index].textColor) << "Player 1: " << playerOneSymbol << "       Player 2: " << playerTwoSymbol << "\n";
        cout << "Take turns placing symbols. Line up three to win. Press T any time to change themes.\n" << resetColor();
        const char sample[3][3] = {{playerOneSymbol, '2', playerTwoSymbol}, {'4', playerOneSymbol, '6'}, {playerTwoSymbol, '8', '9'}};
        for (int row = 0; row < 3; ++row) {
            cout << "   ";
            for (int col = 0; col < 3; ++col) {
                char cell = sample[row][col];
                int ink = cell == playerOneSymbol ? themes[index].xColor : cell == playerTwoSymbol ? themes[index].oColor : themes[index].textColor;
                cout << color(ink) << " " << cell << " " << resetColor();
                if (col < 2) cout << color(themes[index].boardColor) << " | " << resetColor();
            }
            cout << "\n";
            if (row < 2) cout << "   " << color(themes[index].boardColor) << "----+-----+----" << resetColor() << "\n";
        }
        cout << "\n";
        printHighlight((string("Player 1 (") + playerOneSymbol + "), your turn.").c_str());
        printText("Choose a position (1-9), or press T to change theme: \n");
        printStatus("Sample status: Player 1 wins!");
        activeTheme = oldIndex;
        themes[oldIndex] = old;
    }

    int chooseColor(const char* label) {
        cout << "\n" << label << "\n";
        for (int i = 0; i < 8; ++i) cout << (i + 1) << ". " << color(colorValues[i]) << colorNames[i] << resetColor() << "\n";
        int option;
        readNumber("Choose a colour (1-8): ", 1, 8, option);
        return colorValues[option - 1];
    }

    void customizeTheme() {
        int proposed[6];
        int original[6];
        for (int i = 0; i < 6; ++i) original[i] = customColors[i];
        for (int i = 0; i < 6; ++i) proposed[i] = customColors[i];
        cout << "\n"; printHeading("CUSTOM THEME COLOURS");
        const char* labels[6] = {"Board and borders", "X symbol", "O symbol", "Game headings", "General text", "Highlights and menus"};
        for (int i = 0; i < 6; ++i) proposed[i] = chooseColor(labels[i]);
        for (int i = 0; i < 6; ++i) customColors[i] = proposed[i];
        applyCustom();
        previewTheme(5);
        if (yesNo("Use and save this custom theme? (Y/N): ")) {
            activeTheme = 5; savePreference(); printStatus("Custom theme applied and saved.");
        } else {
            for (int i = 0; i < 6; ++i) customColors[i] = original[i];
            applyCustom();
            printStatus("Custom theme changes cancelled.");
        }
    }

    bool pickTheme(bool allowCancel) {
        while (true) {
            cout << "\n"; printHeading("CHOOSE A THEME");
            for (int i = 0; i < 5; ++i) cout << color(themes[i].highlightColor) << (i + 1) << ". " << themes[i].name << resetColor() << "\n";
            cout << color(themes[5].highlightColor) << "6. Custom Theme" << resetColor() << "\n";
            if (allowCancel) cout << "7. Cancel and keep current theme\n";
            int choice; readNumber("Select a theme: ", 1, allowCancel ? 7 : 6, choice);
            if (choice == 7) return false;
            if (choice == 6) { customizeTheme(); return true; }
            previewTheme(choice - 1);
            if (yesNo("Apply this theme? (Y/N): ")) {
                activeTheme = choice - 1; savePreference();
                printStatus((string(themes[activeTheme].name) + " applied.").c_str());
                return true;
            }
        }
    }
}

void initializeThemes() {
#ifdef _WIN32
    HANDLE output = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    if (output == INVALID_HANDLE_VALUE || !GetConsoleMode(output, &mode) || !SetConsoleMode(output, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING)) colorsEnabled = false;
#endif
    setupThemes();
    loadPreference();
    setupThemes();
    savePreference();
}

void selectStartupTheme() {
    cout << "\n"; printHeading("WELCOME TO TIC TAC TOE");
    cout << "Saved theme: " << themes[activeTheme].name << "\n";
    cout << "1. Start with saved theme\n2. Choose a theme\n3. Restore default (Ocean Blue)\n";
    int choice; readNumber("Choose an option: ", 1, 3, choice);
    if (choice == 2) pickTheme(false);
    if (choice == 3) { activeTheme = 0; savePreference(); }
}

void selectCharacters() {
    cout << "\n"; printHeading("CHOOSE PLAYER SYMBOLS");
    cout << "1. X and O (default)\n2. A and B\n3. @ and #\n4. * and +\n5. Enter two custom characters\n";
    int choice;
    readNumber("Choose a symbol set: ", 1, 5, choice);
    if (choice == 1) { playerOneSymbol = 'X'; playerTwoSymbol = 'O'; }
    else if (choice == 2) { playerOneSymbol = 'A'; playerTwoSymbol = 'B'; }
    else if (choice == 3) { playerOneSymbol = '@'; playerTwoSymbol = '#'; }
    else if (choice == 4) { playerOneSymbol = '*'; playerTwoSymbol = '+'; }
    else {
        string symbols;
        while (true) {
            cout << "Enter two different single characters (not digits or T): ";
            if (!getline(cin, symbols)) { cin.clear(); symbols.clear(); }
            if (symbols.size() == 2 && symbols[0] != symbols[1] &&
                symbols[0] != ' ' && symbols[1] != ' ' &&
                symbols[0] != '\t' && symbols[1] != '\t' &&
                (symbols[0] < '0' || symbols[0] > '9') && (symbols[1] < '0' || symbols[1] > '9') &&
                symbols[0] != 'T' && symbols[0] != 't' && symbols[1] != 'T' && symbols[1] != 't') break;
            printStatus("Use exactly two different characters; avoid digits and T.");
        }
        playerOneSymbol = symbols[0]; playerTwoSymbol = symbols[1];
    }
    printStatus((string("Player 1 will use ") + playerOneSymbol + " and Player 2 will use " + playerTwoSymbol + ".").c_str());
}

void openThemeMenu() { pickTheme(true); }
void saveThemePreference() { savePreference(); }

void printText(const char* text) { cout << color(themes[activeTheme].textColor) << text << resetColor(); }
void printHeading(const char* text) { cout << color(themes[activeTheme].headingColor) << "\n==== " << text << " ====\n" << resetColor(); }
void printHighlight(const char* text) { cout << color(themes[activeTheme].highlightColor) << text << resetColor() << "\n"; }
void printStatus(const char* text) { cout << color(themes[activeTheme].highlightColor) << text << resetColor() << "\n"; }
void displayTitle() { printHeading("TIC TAC TOE"); }

void resetBoard() {
    char number = '1';
    for (int row = 0; row < 3; ++row) for (int col = 0; col < 3; ++col) board[row][col] = number++;
}

void displayBoard() {
    Theme& t = themes[activeTheme];
    cout << "\n";
    for (int row = 0; row < 3; ++row) {
        cout << "   ";
        for (int col = 0; col < 3; ++col) {
            char cell = board[row][col];
            int ink = cell == playerOneSymbol ? t.xColor : cell == playerTwoSymbol ? t.oColor : t.textColor;
            cout << color(ink) << " " << cell << " " << resetColor();
            if (col < 2) cout << color(t.boardColor) << " | " << resetColor();
        }
        cout << "\n";
        if (row < 2) cout << "   " << color(t.boardColor) << "----+-----+----" << resetColor() << "\n";
    }
    cout << "\n";
}

bool checkWinner() {
    for (int i = 0; i < 3; ++i)
        if ((board[i][0] == board[i][1] && board[i][1] == board[i][2]) ||
            (board[0][i] == board[1][i] && board[1][i] == board[2][i])) return true;
    return (board[0][0] == board[1][1] && board[1][1] == board[2][2]) ||
           (board[0][2] == board[1][1] && board[1][1] == board[2][0]);
}

bool checkDraw() {
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 3; ++col)
            if (board[row][col] != playerOneSymbol && board[row][col] != playerTwoSymbol) return false;
    return true;
}
