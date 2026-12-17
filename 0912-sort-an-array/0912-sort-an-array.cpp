class Solution {
public:
    void merge(vector<int>& nums, int lb, int ub, int mid){
        int i = lb;
        int j = mid + 1;
        
        vector<int> temp;
        while(i <= mid && j <= ub){
            if(nums[i] <= nums[j]){
                temp.push_back(nums[i]);
                i++;
            }
            else{
                temp.push_back(nums[j]);
                j++;
            }
        }
        while(i <= mid){
            temp.push_back(nums[i]);
            i++;
        }
        while(j <= ub){
            temp.push_back(nums[j]);
            j++;
        }
        for(int i = 0; i < temp.size(); i++){
            nums[lb + i] = temp[i];
        }
    }
    
    void mergesort(vector<int>& nums, int lb, int ub){
        if(lb < ub){
            int mid = lb + (ub - lb)/2;
            mergesort(nums, lb, mid);
            mergesort(nums, mid + 1, ub);
            merge(nums,lb,ub,mid);
        }
    }
    vector<int> sortArray(vector<int>& nums) {
        int lb = 0;
        int ub = nums.size() - 1;
        mergesort(nums,lb,ub);
        return nums;
    }
};
