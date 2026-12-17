class Solution {
public:
    void solve(int i, vector<int>& cand, int target, vector<vector<int>>& result, vector<int>& temp){
        if(i == cand.size()){
            if(target == 0){
                result.push_back(temp);
            }
            return;
        }

        if(cand[i] <= target){
            temp.push_back(cand[i]);
            solve(i, cand, target - cand[i], result, temp);
            temp.pop_back();
        }
        solve(i + 1, cand, target, result, temp);
    }

    vector<vector<int>> combinationSum(vector<int>& cand, int target) {
        vector<vector<int>> result;
        vector<int> temp;
        solve(0, cand, target, result, temp);

        return result;
    }
};
