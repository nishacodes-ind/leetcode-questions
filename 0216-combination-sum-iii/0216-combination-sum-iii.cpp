class Solution {
public:

    void generatecomb(vector<vector<int>>& ans, vector<int>& temp, int k, int target, int start){
        if(target == 0 && temp.size() == k){
            ans.push_back(temp);
            return;
        }

        if(target < 0 || k < temp.size()) return;

        for(int i = start; i <= 9; i++){
            temp.push_back(i);
            generatecomb(ans, temp, k, target - i, i + 1);
            temp.pop_back();
        }
    }
    vector<vector<int>> combinationSum3(int k, int n) {
        vector<vector<int>> ans;
        vector<int> temp;
        generatecomb(ans, temp, k, n, 1);
        return ans;
    }
};
