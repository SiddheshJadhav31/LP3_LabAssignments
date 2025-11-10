#include <iostream>
#include <string>
#include <vector>

using namespace std;

class Solution {
public:
    bool isSafe(int row, int col, vector<string> &board, int n) {

        // Check upper diagonal
        int r = row, c = col;
        while (r >= 0 && c >= 0) {
            if (board[r][c] == 'Q') return false;
            r--; c--;
        }

        // Check left side (same row)
        r = row; c = col;
        while (c >= 0) {
            if (board[r][c] == 'Q') return false;
            c--;
        }

        // Check lower diagonal
        r = row; c = col;
        while (r < n && c >= 0) {
            if (board[r][c] == 'Q') return false;
            r++; c--;
        }

        return true;
    }

    void solve(int col, vector<string> &board, vector<vector<string>> &ans, int n) {
        if (col == n) {
            ans.push_back(board);
            return;
        }

        for (int row = 0; row < n; row++) {
            if (isSafe(row, col, board, n)) {
                board[row][col] = 'Q';
                solve(col + 1, board, ans, n);
                board[row][col] = '.'; // Backtrack
            }
        }
    }

    vector<vector<string>> solveNQueens(int n, int preRow, int preCol) {
        vector<vector<string>> ans;
        vector<string> board(n, string(n, '.'));

        // ✅ Place the first Queen (given in PS)
        board[preRow][preCol] = 'Q';

        // Continue to fill next columns
        solve(preCol + 1, board, ans, n);
        return ans;
    }
};

int main() {
    Solution obj;
    int n, r, c;
    cout << "Enter N: ";
    cin >> n;
    cout << "Enter position of first Queen (row col): ";
    cin >> r >> c;

    vector<vector<string>> solutions = obj.solveNQueens(n, r, c);

    if (solutions.size() == 0) {
        cout << "No valid arrangement exists with the first Queen fixed there.\n";
    } else {
        cout << "Solutions:\n";
        for (auto &sol : solutions) {
            for (auto &row : sol) cout << row << endl;
            cout << endl;
        }
    }
}
