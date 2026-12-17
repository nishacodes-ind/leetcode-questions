class Solution {
public:
    long long beautifulSubarrays(vector<int>& nums) {
        int n = nums.size();
        long long prefix = 0;
        unordered_map<int,int>mp;
        mp[0] = 1;

        long long ans = 0;

        for(int i=0;i<n;i++){
            prefix ^= nums[i];
            ans += mp[prefix];
            mp[prefix]++;
        }
        return ans;
    }
};
