class Solution {
public:
    void findsubset(int i, vector<vector<int>>& result, vector<int>& temp, vector<int>& nums){
        if(i >= nums.size()){
            result.push_back(temp);
            return;
        }

        temp.push_back(nums[i]);
        findsubset(i + 1, result, temp, nums);
        temp.pop_back();
        findsubset(i + 1, result, temp, nums);
    }
    vector<vector<int>> subsets(vector<int>& nums) {
        vector<vector<int>> result;
        vector<int> temp;
        findsubset(0, result, temp, nums);

        return result;
    }
};
