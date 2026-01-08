#include <iostream>
#include <cmath>
using namespace std;



//                               Time Complexity: O(N!)


int N;
int board[20];   // board[row] = column position of queen

// Function to check if a queen can be placed safely
bool isSafe(int row, int col) {
    for (int i = 0; i < row; i++) {
        // Check same column or diagonal
        if (board[i] == col || abs(board[i] - col) == row - i)
            return false;
    }
    return true;
}

// DFS function to place queens
void dfs(int row) {
    // If all queens are placed, print solution
    if (row == N) {
        for (int i = 0; i < N; i++)
            cout << board[i] << " ";
        cout << endl;
        return;
    }

    // Try placing queen in every column of current row
    for (int col = 0; col < N; col++) {
        if (isSafe(row, col)) {
            board[row] = col;   // Place queen
            dfs(row + 1);       // Recursive DFS call
            // Backtracking happens automatically
        }
    }
}

int main() {
    cout << "Enter number of queens: ";
    cin >> N;

    dfs(0);

    return 0;
}
