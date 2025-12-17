#include <iostream>
using namespace std;

char board[3][3];
int xCount = 0, oCount = 0;
char currentPlayer = 'X';

void initializeBoard() {
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            board[i][j] = ' ';
    xCount = 0;
    oCount = 0;
    currentPlayer = 'X'; // reset to X at start
}

void printBoard() {
    cout << "\n";
    for (int i = 0; i < 3; ++i) {
        cout << " " << board[i][0] << " | " << board[i][1] << " | " << board[i][2] << "\n";
        if (i < 2) cout << "---|---|---\n";
    }
    cout << "\n";
}

bool isWin(char player) {
    for (int i = 0; i < 3; ++i)
        if ((board[i][0] == player && board[i][1] == player && board[i][2] == player) ||
            (board[0][i] == player && board[1][i] == player && board[2][i] == player))
            return true;

    if ((board[0][0] == player && board[1][1] == player && board[2][2] == player) ||
        (board[0][2] == player && board[1][1] == player && board[2][0] == player))
        return true;

    return false;
}

void switchPlayer() {
    currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
}

void placeOrMovePiece() {
    int row, col;
    printBoard();

    if ((currentPlayer == 'X' && xCount < 3) || (currentPlayer == 'O' && oCount < 3)) {
        cout << "Player " << currentPlayer << ", place your piece (row and column 0-2): ";
        cin >> row >> col;

        if (board[row][col] != ' ') {
            cout << "That spot is taken. Try again.\n";
            placeOrMovePiece();
            return;
        }

        board[row][col] = currentPlayer;
        if (currentPlayer == 'X') xCount++;
        else oCount++;
    } else {
        int fromRow, fromCol;
        cout << "Player " << currentPlayer << ", move your piece.\n";
        cout << "Enter current position (row and column): ";
        cin >> fromRow >> fromCol;

        if (board[fromRow][fromCol] != currentPlayer) {
            cout << "That's not your piece. Try again.\n";
            placeOrMovePiece();
            return;
        }

        cout << "Enter new position (row and column): ";
        cin >> row >> col;

        if (board[row][col] != ' ') {
            cout << "That spot is taken. Try again.\n";
            placeOrMovePiece();
            return;
        }

        board[fromRow][fromCol] = ' ';
        board[row][col] = currentPlayer;
    }
}

void playGame() {
    initializeBoard();

    while (true) {
        placeOrMovePiece();

        if (isWin(currentPlayer)) {
            printBoard();
            cout << "Player " << currentPlayer << " wins!\n";
            break;
        }

        switchPlayer();
    }
}

int main() {
    cout << "Welcome to 3-Piece Moveable Tic-Tac-Toe!\n";
    char playAgain;
    do {
        playGame();
        cout << "\nDo you want to play again? (y/n): ";
        cin >> playAgain;
    } while (tolower(playAgain) == 'y');

    cout << "Thanks for playing!\n";
    return 0;
}
