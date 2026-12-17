class Solution {
public:

    int countOverlap(vector<vector<int>>& A, vector<vector<int>>& B, int row, int col){
        int n = A.size();
        int count = 0;

        for(int i = 0; i < n; i++){
            for(int j = 0; j < n; j++){
                int B_i = i + row;
                int B_j = j + col;

                if(B_i < 0 || B_i >= n || B_j < 0 || B_j >= n)
                    continue;
                if(A[i][j] == 1 && B[B_i][B_j] == 1)
                    count++;
            }
        }
        return count;
    }
    int largestOverlap(vector<vector<int>>& A, vector<vector<int>>& B) {
        int n = A.size();

        int maxOverlap = 0;

        for(int row = -n+1; row < n; row++){
            for(int col = -n+1; col < n; col++){
                int count = countOverlap(A, B, row, col);
                maxOverlap = max(maxOverlap, count);
            }
        }
        return maxOverlap;
    }
};