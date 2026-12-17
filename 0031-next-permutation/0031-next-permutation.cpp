class Solution {
public:
    void nextPermutation(vector<int>& nums) {
        int element = -1;
        int n = nums.size();
        for(int i = n - 1; i > 0; i--){
            if(nums[i] > nums[i - 1]){
                element = i - 1;
                break;
            }
        }

        if(element != -1){
            int swap_idx = element;
            for(int j = n - 1; j >= (element + 1); j--){
                if(nums[j] > nums[element]){
                    swap_idx = j;
                    break;
                }
            }
            swap(nums[element],nums[swap_idx]);
        }
        reverse(nums.begin() + (element + 1), nums.end());
    }
};
