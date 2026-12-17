class Solution {
public:
    long long countMajoritySubarrays(vector<int>& nums, int target) {
        unordered_map<int,int>mp;
        int currSum = 0;
        mp[0] = 1;
        long long validleftidx = 0;
        
        long long res = 0;
        for(int i = 0; i < nums.size(); i++){
            if(nums[i] == target){
                validleftidx += mp[currSum];
                currSum += 1;
            }
            else{
                currSum -= 1;
                validleftidx -= mp[currSum];
            }
            mp[currSum] += 1;
            res += validleftidx;
        }
        return res;
    }
};
