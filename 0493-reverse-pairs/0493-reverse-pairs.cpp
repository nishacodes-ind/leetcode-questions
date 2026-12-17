class Solution {
public:
    void merge(vector<int>& nums, int mid, int lb, int ub){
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
            nums[i + lb] = temp[i];
        }

    }
    int count(vector<int>& nums, int mid, int lb, int ub){
        int cnt = 0;
        int right = mid + 1;
        for(int i = lb; i <= mid; i++){
            while(right <= ub && nums[i] > 2LL * nums[right]){
                right++;
            }
            cnt += (right - (mid + 1)); 
        }
        return cnt;
    }
    int mergesort(vector<int>& nums, int lb, int ub){
        int cnt = 0;
        if(lb < ub){
            int mid = lb + (ub - lb)/2;
            cnt += mergesort(nums, lb, mid);
            cnt += mergesort(nums, mid + 1, ub);
            cnt += count(nums, mid, lb, ub);
            merge(nums, mid, lb, ub);
        }
        return cnt;
    }
    int reversePairs(vector<int>& nums) {
        int n = nums.size();
        return mergesort(nums, 0, n - 1);
    }
};
