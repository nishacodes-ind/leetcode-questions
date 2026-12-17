class Solution {
public:
    bool sumArr(vector<int>& nums, int thres, int div){
        int sum = 0;

        for(int i = 0; i < nums.size(); i++){
            sum += ceil(double(nums[i])/double (div));
        }

        return sum <= thres;
    }

    int smallestDivisor(vector<int>& nums, int thres) {
        int low = 1;
        int high = *max_element(nums.begin(),nums.end());
        int ans = -1;

        while(low <= high){
            int mid = low + (high - low)/2;

            if(sumArr(nums,thres,mid)){
                ans = mid;
                high = mid - 1; 
            }
            else{
                low = mid + 1;
            }
        }

        return ans;
    }
};
