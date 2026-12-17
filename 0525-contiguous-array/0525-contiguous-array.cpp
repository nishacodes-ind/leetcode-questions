class Solution {
public:
    int findMaxLength(vector<int>& nums) {
        int maxLen = 0;
        int sum = 0;
        unordered_map<int,int>map;

        map[0] = -1;

        for(int i=0;i<nums.size();i++){
            if(nums[i] == 0){
                sum += -1;
            }
            else{
                sum += nums[i];
            }
            if(map.find(sum) != map.end()){
                maxLen = max(maxLen, i - map[sum]);
            }
            else{
                map[sum] = i;
            }

        }
        return maxLen;
    }
};
