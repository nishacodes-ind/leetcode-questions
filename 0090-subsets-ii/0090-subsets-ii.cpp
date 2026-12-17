class Solution {
public:

    void gensubset(vector<vector<int>>& finalsubset, vector<int>& ans, vector<int>& nums, int idx){
        if(idx == nums.size()){
            finalsubset.push_back(ans);
            return;
        }
        ans.push_back(nums[idx]);
        gensubset(finalsubset, ans, nums, idx + 1);
        ans.pop_back();

        int i = idx + 1;
        while(i < nums.size() && nums[i] == nums[i - 1]) i++;
        gensubset(finalsubset, ans, nums, i);

    }
    vector<vector<int>> subsetsWithDup(vector<int>& nums) {
        sort(nums.begin(),nums.end());
        vector<vector<int>> finalsubset;
        vector<int> ans;

        gensubset(finalsubset, ans, nums, 0);

        return finalsubset;

    }
};
