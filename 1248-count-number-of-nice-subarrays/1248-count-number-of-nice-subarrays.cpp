class Solution {
public:
    int subarr(vector<int>& nums, int k){
        if(k < 0)   return 0;

        int n = nums.size();
        int l = 0; 
        int r = 0;
        int count = 0;
        int sum = 0;

        while(r < n){
            sum += (nums[r] % 2);
            while(sum > k){
                sum -= (nums[l] % 2);
                l++;
            }
            count += (r - l + 1);
            r++; 
        }
        return count;
    }
    int numberOfSubarrays(vector<int>& nums, int k) {
        int n = nums.size();

        for(int i = 0; i < n; i++){
            if(nums[i] % 2 == 0){
                nums[i] = 0;
            }
        }

        return subarr(nums, k) - subarr(nums, k - 1);
    }
};