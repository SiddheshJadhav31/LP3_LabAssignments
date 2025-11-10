#include <iostream>
#include <string>
#include <vector>
using namespace std;

bool isSafe(int row, int col, vector<string> &board, int n){

    // Check row
    for(int j = 0; j < n; j++)
        if(j != col && board[row][j] == 'Q')
            return false;

    // Check column
    for(int i = 0; i < n; i++)
        if(i != row && board[i][col] == 'Q')
            return false;

    // Check upper-left diagonal
    for(int i=row-1, j=col-1; i>=0 && j>=0; i--, j--)
        if(board[i][j] == 'Q')
            return false;

    // Check upper-right diagonal
    for(int i=row-1, j=col+1; i>=0 && j<n; i--, j++)
        if(board[i][j] == 'Q')
            return false;

    // Check lower-left diagonal
    for(int i=row+1, j=col-1; i<n && j>=0; i++, j--)
        if(board[i][j] == 'Q')
            return false;

    // Check lower-right diagonal
    for(int i=row+1, j=col+1; i<n && j<n; i++, j++)
        if(board[i][j] == 'Q')
            return false;

    return true;
}


void solve(int col, vector<string> &board, vector<vector<string> > &ans, int n, int preRow, int preCol){
    if(col == n){
        ans.push_back(board);
        return;
    }

    // ✅ Skip the column where the queen is already placed
    if(col == preCol){
        solve(col + 1, board, ans, n, preRow, preCol);
        return;
    }

    for(int row = 0; row < n; row++){
        if(isSafe(row, col, board, n)){
            board[row][col] = 'Q';
            solve(col+1, board, ans, n, preRow, preCol);
            board[row][col] = 'X';
        }
    }
}

vector<vector<string> > NQueens(int n, int preRow, int preCol){
    vector<vector<string> > ans;
    vector<string> board(n, string(n,'X'));

    board[preRow][preCol] = 'Q'; 

    // ✅ Start from column 0 (NOT from preCol+1)
    solve(0, board, ans, n, preRow, preCol);

    return ans;
}

int main(){
    int n, r, c;
    cout << "Enter N: ";
    cin >> n;
    cout << "Enter position of first Queen (row col): ";
    cin >> r >> c;

    r--; c--; // convert to 0-based indexing

    vector<vector<string> > solutions = NQueens(n, r, c);

    if(solutions.empty()){
        cout << "No solution exists.\n";
        return 0;
    }

    for(auto sol : solutions){
        for(auto row : sol){
            cout << row << endl;
        }
        cout << "-------------" << endl;
    }
}
