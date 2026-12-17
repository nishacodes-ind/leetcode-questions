class Solution {
public:
    int t[501][501];

    int solve(int l, int r, vector<int>& cumSum){
        if(l >= r)
            return 0;

        if(t[l][r] != -1){
            return t[l][r];
        }

        int score = 0;
        for(int mid = l; mid <= r-1; mid++){
            int leftSum = cumSum[mid] - (l-1 >= 0 ? cumSum[l-1] : 0);  //l to mid
            int rightSum = cumSum[r] - cumSum[mid];    //mid+1 to r

            if(leftSum < rightSum){
                score = max(score, leftSum + solve(l, mid, cumSum));
            }
            else if(leftSum > rightSum){
                score = max(score, rightSum + solve(mid+1, r, cumSum));
            }
            else{
                score = max({score, leftSum + solve(l, mid, cumSum), rightSum + solve(mid+1, r, cumSum)});
            }
        }
        return t[l][r] = score;
    }
    int stoneGameV(vector<int>& stone) {
        int n = stone.size();

        vector<int> cumSum(n, 0);
        cumSum[0] = stone[0];
        for(int i = 1; i < n; i++){
            cumSum[i] = cumSum[i - 1] + stone[i];
        }

        memset(t, -1, sizeof(t));
        return solve(0, n-1, cumSum);
    }
};