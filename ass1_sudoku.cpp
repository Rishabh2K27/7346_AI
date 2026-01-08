#include <iostream>
#include <vector>
using namespace std;

#define N 9

// Function to print Sudoku board
void printBoard(vector<vector<int>> &board) {
    cout << "\n";
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++)
            cout << board[i][j] << " ";
        cout << endl;
    }
}

// Check if placing num at board[row][col] is valid
bool isSafe(vector<vector<int>> &board, int row, int col, int num) {
    // Check row
    for (int x = 0; x < N; x++)
        if (board[row][x] == num) return false;

    // Check column
    for (int x = 0; x < N; x++)
        if (board[x][col] == num) return false;

    // Check 3x3 box
    int startRow = row - row % 3;
    int startCol = col - col % 3;
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (board[i + startRow][j + startCol] == num)
                return false;

    return true;
}

// Recursive DFS / backtracking function
bool solveSudoku(vector<vector<int>> &board) {
    for (int row = 0; row < N; row++) {
        for (int col = 0; col < N; col++) {
            if (board[row][col] == 0) { // Empty cell
                for (int num = 1; num <= 9; num++) {
                    if (isSafe(board, row, col, num)) {
                        board[row][col] = num;
                        if (solveSudoku(board))
                            return true;
                        board[row][col] = 0; // Backtrack
                    }
                }
                return false; // No valid number found
            }
        }
    }
    return true; // Solved
}

int main() {
    vector<vector<int>> board(N, vector<int>(N, 0));

    cout << "Enter the Sudoku board (0 for empty cells):\n";
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            cin >> board[i][j];

    cout << "\nInitial Board:";
    printBoard(board);

    if (solveSudoku(board)) {
        cout << "\nSolved Sudoku:";
        printBoard(board);
    } else {
        cout << "\nNo solution exists for the given board.\n";
    }

    return 0;
}
