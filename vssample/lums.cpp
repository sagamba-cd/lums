#include <iostream>
using namespace std;

char board[3][3];
int xCount = 0, oCount = 0;
char currentPlayer = 'X';
 
void initializeBoard() {
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            board[i][j] = ' ';
}

void printBoard() {
    cout << "\n";
    for (int i = 0; i < 3; ++i) {
        cout << " " << board[i][0] << " | " << board[i][1] << " | " << board[i][2] << "\n";
        if (i < 2) cout << "---|---|---\n";
    }
    cout << "\n";
}
int main(){
    initializeBoard();
    printBoard();
    return 0;
}