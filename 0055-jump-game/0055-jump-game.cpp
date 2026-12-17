class Solution {
public:
    bool canJump(vector<int>& nums) {
        int maxsearch=0;
        for(int i=0;i<nums.size();i++){
            if(maxsearch<i) return false;
            maxsearch=max(maxsearch,nums[i]+i);
        }
        return true;
    }
};
