#include <iostream>
using namespace std;
void printBoard(char board[3][3]) {
    cout << "\n";
    for (int i = 0; i < 3; i++) {
        cout << " ";
        for (int j = 0; j < 3; j++) {
            cout << board[i][j];
            if (j < 2) cout << " | ";
        }
        cout << "\n";
        if (i < 2) cout << "---+---+---\n";
    }
    cout << "\n";
}

bool checkWin(char board[3][3], char sign) {
    // Rows
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == sign && board[i][1] == sign && board[i][2] == sign)
            return true;
    }
    // Columns
    for (int j = 0; j < 3; j++) {
        if (board[0][j] == sign && board[1][j] == sign && board[2][j] == sign)
            return true;
    }
    // Diagonals
    if (board[0][0] == sign && board[1][1] == sign && board[2][2] == sign)
        return true;

    if (board[0][2] == sign && board[1][1] == sign && board[2][0] == sign)
        return true;

    return false;
}
int main() {
    cout << "TIC TAC TOE GAME\n";
    cout << "Rules:\n";
    cout << "1. Enter row and column numbers (0-2).\n";
    cout << "2. Player 1 = X, Player 2 = O\n\n";

    char board[3][3];
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            board[i][j] = ' ';
        }
    }

    string p1, p2;
    cout << "Enter Player 1 Name: ";
    getline(cin, p1);
    cout << "Enter Player 2 Name: ";
    getline(cin, p2);
    for (int turn = 0; turn < 9; turn++) {
        printBoard(board);

        int r, c;
        char symbol = (turn % 2 == 0) ? 'X' : 'O';
        string currentPlayer = (symbol == 'X') ? p1 : p2;

        cout << currentPlayer << " (" << symbol << "), enter row and column: ";
        cin >> r >> c;

        // Validation : yeh krna bhool gya tha
        if (r < 0 || r > 2 || c < 0 || c > 2) {
            cout << "Invalid position. Try again.\n";
            turn--;
            continue;
        }

        if (board[r][c] != ' ') {
            cout << "Cell already filled. Try again.\n";
            turn--;
            continue;
        }


        board[r][c] = symbol;

        if (checkWin(board, symbol)) {
            printBoard(board);
            cout << "Winner: " << currentPlayer << "\n";
            return 0;
        }
    }

    printBoard(board);
    cout << "Match Draw\n";

    return 0;
}
