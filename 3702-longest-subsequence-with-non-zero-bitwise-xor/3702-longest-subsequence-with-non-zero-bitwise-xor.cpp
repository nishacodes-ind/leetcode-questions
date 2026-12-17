class Solution {
public:
    int longestSubsequence(vector<int>& nums) {
        int n = nums.size();

        int resXor = 0;
        bool allZero = true;

        for(int &x : nums){
            resXor = (resXor ^ x);

            if(x != 0){
                allZero = false;
            } 
        }
        if(allZero){
            return 0;
        }

        return (resXor == 0) ? n-1 : n;
    }
};