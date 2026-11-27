#include<iostream>
#include "Game.h"
using namespace std;

char board[3][3];
// Reset the board

void resetBoard(){
	char number='1';
	
	for(int i=0;i<3;i++){
		
		for(int j=0;j<3;j++){
			
			board[i][j]=number;
			number++;
		}
	}
}
// Display the board
void displayBoard()
{
    cout << "\n";

    for (int i = 0; i < 3; i++)
    {
      cout << " ";

        for (int j = 0; j < 3; j++)
        {
            cout << board[i][j];

            if (j < 2)
                cout << "  |  ";
        }

        cout << endl;
        

        if (i < 2)
            cout << "----|-----|----" << endl;
    }

    cout << "\n";
}
bool checkWinner(){
	//check rows
	for(int i=0;i<3;i++){
		if(board[i][0]==board[i][1]&&board[i][1]==board[i][2]){
			return true;
		}
	}
	//check columns
	for(int j=0;j<3;j++){
		if(board[0][j]==board[1][j]&&board[1][j]==board[2][j]){
			return true;
		}
	}
	//check main diagonal
	if(board[0][0]==board[1][1]&&board[1][1]==board[2][2]){
		return true;
	}
	//check other diagonal
	if(board[0][2]==board[1][1]&&board[1][1]==board[2][0]){
		return true;
	}
	return false;
}
//check for a draw
bool checkDraw(){

for(int i=0;i<3;i++){
	for(int j=0;j<3;j++){
		if(board[i][j]!='X'&&
		board[i][j]!='O'){
			return false;
		}
	}
}
return true;
}
