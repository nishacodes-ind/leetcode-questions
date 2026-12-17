class Solution {
public:
    vector<vector<int>> shiftGrid(vector<vector<int>>& grid, int k) {
        
        int row = grid.size();
        int col = grid[0].size();
        k = k % (row * col);

        for(int i = 0; i < k; i++){
           
            int prev = grid[row - 1][col - 1];

            for(int r = 0; r < row; r++){
                for(int c = 0; c < col; c++){
                    int curr = grid[r][c];
                    grid[r][c] = prev;
                    prev = curr;
                    
                }
            }
        }
        return grid;
    }
};