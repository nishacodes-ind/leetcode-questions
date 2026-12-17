class Solution {
public:
    int totalFruit(vector<int>& nums) {
        int n = nums.size();
        int l = 0;
        int r = 0;
        int maxlen = 0;

        unordered_map<int,int> map;

        while(r < n){
            map[nums[r]]++;
            if(map.size() > 2){
                map[nums[l]]--;
                if(map[nums[l]] == 0){
                    map.erase(nums[l]);
                }
                l++;
                
            }
            if(map.size() <= 2){
                maxlen = max(maxlen, (r - l + 1));
            }
            r++;
        }
        return maxlen;
    }
};
