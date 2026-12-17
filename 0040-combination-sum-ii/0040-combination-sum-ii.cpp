class Solution {
public:

    void gencomb(vector<int>& cand, int target, vector<vector<int>>& ans, vector<int>& curr, int idx){
        if(target == 0){
            ans.push_back(curr);
            return;
        }

        for(int i = idx; i < cand.size(); i++){
            if(i > idx && cand[i] == cand[i - 1]) continue;
            if(cand[i] > target) break;
            curr.push_back(cand[i]);
            gencomb(cand, target - cand[i], ans, curr, i + 1);
            curr.pop_back();
        }
    }
    vector<vector<int>> combinationSum2(vector<int>& cand, int target) {
        sort(cand.begin(), cand.end());
        vector<vector<int>> ans;
        vector<int> curr;
        gencomb(cand, target, ans, curr, 0);
        return ans;

    }
};