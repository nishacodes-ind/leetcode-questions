class Solution {
public:
    int countSubarr(vector<int>& nums, int maxSum){
        int currSum = 0;
        int count = 1;
        for(int i=0;i<nums.size();i++){
            if((nums[i] + currSum) > maxSum){
                count++;
                currSum = nums[i];
            }
            else{
                currSum += nums[i];
            }
        }
        return count;
    }
    int splitArray(vector<int>& nums, int k) {
        int low = *max_element(nums.begin(),nums.end());
        int high = accumulate(nums.begin(),nums.end(),0);
        int ans = 0;
        while(low <= high){
            int mid = low + (high - low)/2;

            if(countSubarr(nums,mid) > k){
                low = mid + 1;
            }
            else{
                ans = mid;
                high = mid - 1;
            }
        }
        return ans;
    }
};
