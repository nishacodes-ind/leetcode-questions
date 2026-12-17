class Solution {
public:

    void solve(vector<vector<string>>& result, vector<string>& board, vector<int>& lowerdiagonal, vector<int>& upperdiagonal, vector<int>& leftrow, int n, int col){
        if(col == n){
            result.push_back(board);
            return;
        }
        for(int row = 0; row < n; row++){
            if(lowerdiagonal[row + col] == 0 && upperdiagonal[n - 1 + col - row] == 0 && leftrow[row] == 0){
                board[row][col] = 'Q';
                lowerdiagonal[row + col] = 1;
                upperdiagonal[n - 1 + col - row] = 1;
                leftrow[row] = 1;

                solve(result, board, lowerdiagonal, upperdiagonal, leftrow, n, col + 1);

                board[row][col] = '.';
                lowerdiagonal[row + col] = 0;
                upperdiagonal[n - 1 + col - row] = 0;
                leftrow[row] = 0;
            }
        }
    }

    vector<vector<string>> solveNQueens(int n) {
        vector<vector<string>> result;
        vector<string> board(n);
        string s(n,'.');

        for(int i = 0; i < n; i++){
            board[i] = s;
        }

        vector<int> lowerdiagonal(2 * n - 1, 0), upperdiagonal(2 * n - 1, 0), leftrow(n, 0);

        solve(result, board, lowerdiagonal, upperdiagonal, leftrow, n, 0);

        return result;
    }
};
