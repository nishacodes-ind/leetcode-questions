class Solution {
public:

    int atmost(vector<int>& nums, int k){
        int n = nums.size();
        int l = 0;
        int r = 0;
        int count = 0;

        unordered_map<int,int> map;

        while(r < n){
            map[nums[r]]++;
            while(map.size() > k){
                map[nums[l]]--;
                if(map[nums[l]] == 0){
                    map.erase(nums[l]);
                }
                l++;
            }
            count += (r - l + 1);
            r++;
        }
        return count;
    }
    int subarraysWithKDistinct(vector<int>& nums, int k) {
        return atmost(nums, k) - atmost(nums, k - 1);
    }
};