#ifndef GAME_H
#define GAME_H

extern char board[3][3];
extern char playerOneSymbol;
extern char playerTwoSymbol;

struct Theme {
    const char* name;
    int boardColor;
    int xColor;
    int oColor;
    int headingColor;
    int textColor;
    int highlightColor;
};

void resetBoard();
void displayBoard();
bool checkWinner();
bool checkDraw();
void initializeThemes();
void selectStartupTheme();
void selectCharacters();
void openThemeMenu();
void saveThemePreference();
void displayTitle();
void printText(const char* text);
void printHeading(const char* text);
void printHighlight(const char* text);
void printStatus(const char* text);

#endif
