#include <iostream>
#include <vector>
#include <limits>
using namespace std;

vector<vector<char>> board(3, vector<char>(3, '_'));

// Print board
void printBoard() {
    cout << "\n";
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++)
            cout << board[i][j] << " ";
        cout << endl;
    }
}

// Check winner
int checkWinner(const vector<vector<char>> &b) {
    for (int i = 0; i < 3; i++) {
        if (b[i][0] == b[i][1] && b[i][1] == b[i][2] && b[i][0] != '_')
            return b[i][0] == 'X' ? 1 : -1;
        if (b[0][i] == b[1][i] && b[1][i] == b[2][i] && b[0][i] != '_')
            return b[0][i] == 'X' ? 1 : -1;
    }
    if (b[0][0] == b[1][1] && b[1][1] == b[2][2] && b[0][0] != '_')
        return b[0][0] == 'X' ? 1 : -1;
    if (b[0][2] == b[1][1] && b[1][1] == b[2][0] && b[0][2] != '_')
        return b[0][2] == 'X' ? 1 : -1;
    return 0;
}

// Check if moves left
bool movesLeft(const vector<vector<char>> &b) {
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (b[i][j] == '_') return true;
    return false;
}

// Minimax algorithm
int minimax(vector<vector<char>> &b, bool isMax) {
    int winner = checkWinner(b);
    if (winner != 0) return winner;
    if (!movesLeft(b)) return 0; // Draw

    if (isMax) {
        int best = numeric_limits<int>::min();
        for (int i = 0; i < 3; i++)
            for (int j = 0; j < 3; j++)
                if (b[i][j] == '_') {
                    b[i][j] = 'X';
                    best = max(best, minimax(b, false));
                    b[i][j] = '_';
                }
        return best;
    } else {
        int best = numeric_limits<int>::max();
        for (int i = 0; i < 3; i++)
            for (int j = 0; j < 3; j++)
                if (b[i][j] == '_') {
                    b[i][j] = 'O';
                    best = min(best, minimax(b, true));
                    b[i][j] = '_';
                }
        return best;
    }
}

// Find the best move for AI
pair<int,int> findBestMove(char aiChar) {
    int bestVal = (aiChar == 'X') ? numeric_limits<int>::min() : numeric_limits<int>::max();
    pair<int,int> bestMove = {-1,-1};

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == '_') {
                board[i][j] = aiChar;
                int moveVal = minimax(board, aiChar == 'O');
                board[i][j] = '_';

                if ((aiChar == 'X' && moveVal > bestVal) || (aiChar == 'O' && moveVal < bestVal)) {
                    bestVal = moveVal;
                    bestMove = {i,j};
                }
            }
        }
    }
    return bestMove;
}

int main() {
    char playerChar;
    cout << "Choose your symbol (X/O): ";
    cin >> playerChar;
    char aiChar = (playerChar == 'X') ? 'O' : 'X';
    bool playerTurn = (playerChar == 'X');

    printBoard();

    while (true) {
        if (playerTurn) {
            int r,c;
            cout << "\nYour move (row col 0-based): ";
            cin >> r >> c;
            if (r < 0 || r > 2 || c < 0 || c > 2 || board[r][c] != '_') {
                cout << "Invalid move! Try again.\n";
                continue;
            }
            board[r][c] = playerChar;
        } else {
            cout << "\nAI is making its move...\n";
            pair<int,int> move = findBestMove(aiChar);
            board[move.first][move.second] = aiChar;
        }

        printBoard();

        int winner = checkWinner(board);
        if (winner == 1) {
            cout << "\nX wins!\n";
            break;
        } else if (winner == -1) {
            cout << "\nO wins!\n";
            break;
        } else if (!movesLeft(board)) {
            cout << "\nGame is a draw!\n";
            break;
        }

        playerTurn = !playerTurn;
    }

    return 0;
}
