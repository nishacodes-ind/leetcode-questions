class Solution {
public:
    int maximumLength(vector<int>& nums) {
        unordered_map<long long,int> mp;
        int ans = 1;
        int n =nums.size(); 

        for(int i = 0; i < n; i++){
            mp[nums[i]]++;
        }
        if(mp.count(1)){
            if(mp[1] % 2 == 0){
                ans = max(ans, mp[1] - 1);
            }
            else{
                ans = max(ans,mp[1]);
            }
        }

        for(int i = 0; i < n; i++){
            if(nums[i] == 1){
                continue;
            }
            int len = 0;
            long long curr = nums[i];

            while(mp[curr] >= 2){
                len += 2;
                curr *= curr;
            }
            if(mp[curr] >= 1){
                len++;
            }
            else{
                len--;
            }
            ans = max(len,ans);
        }
        return ans;
    }
};
