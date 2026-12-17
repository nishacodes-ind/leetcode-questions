class Solution {
public:
    bool searchRow(vector<vector<int>>& mat, int target, int row){
        int n = mat[0].size();

        int start = 0, end = n - 1;
        while(start <= end){
            int mid = start + (end - start) / 2;
            if(mat[row][mid] == target){
                return true;
            }
            else if(mat[row][mid] > target){
                end = mid - 1;
            }
            else{
                start = mid + 1;
            }
        }
        return false;
    }
    bool searchMatrix(vector<vector<int>>& mat, int target) {
       int m = mat.size();
       int n = mat[0].size();

       int srow = 0, erow = m - 1;

       while(srow <= erow){
            int midrow = srow + (erow - srow) / 2;
            if(target >= mat[midrow][0] && target <= mat[midrow][n - 1]){
                    return searchRow(mat, target, midrow);
            }
            else if(target > mat[midrow][n - 1]){
                srow = midrow + 1;
            }
            else{
                erow = midrow - 1;
            }
       }
       return false;
    }
};
