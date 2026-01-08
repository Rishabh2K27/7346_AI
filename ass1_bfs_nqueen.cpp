#include <iostream>
#include <queue>
#include <vector>
#include <cmath>
using namespace std;

//                    Time Complexity: O(N!)

struct State {
    vector<int> board; // board[row] = column
    int row;           // number of queens placed
};

// Check if queen placement is safe
bool isSafe(const vector<int>& board, int currentRow, int col) {
    for (int i = 0; i < currentRow; i++) {
        if (board[i] == col ||
            abs(board[i] - col) == currentRow - i)
            return false;
    }
    return true;
}

void solveNQueenBFS(int N) {
    queue<State> q;

    // Initial empty state
    q.push({vector<int>(N, -1), 0});

    while (!q.empty()) {
        State current = q.front();
        q.pop();

        // If all queens are placed, print solution
        if (current.row == N) {
            for (int i = 0; i < N; i++)
                cout << current.board[i] << " ";
            cout << endl;
            continue;
        }

        // Try all columns for the current row
        for (int col = 0; col < N; col++) {
            if (isSafe(current.board, current.row, col)) {
                State next = current;
                next.board[current.row] = col;
                next.row++;
                q.push(next);
            }
        }
    }
}

int main() {
    int N;
    cout << "Enter number of queens: ";
    cin >> N;

    solveNQueenBFS(N);
    return 0;
}
