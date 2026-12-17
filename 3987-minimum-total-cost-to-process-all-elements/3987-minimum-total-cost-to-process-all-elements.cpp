class Solution {
public:
    const int M = 1e9 + 7;
    int minimumCost(vector<int>& nums, int k) {
        long long op = 0;
        long long res = k;
        for(int i = 0; i < nums.size(); i++){
            if(nums[i] > res){
                int need = nums[i] - res;
                int curr_op = (need + k - 1) /k; //to obtain a ceil value
                op += curr_op;
                res += curr_op * k;
            }
            res -= nums[i];
        }
        if(op % 2 == 0){
            long long a = (op / 2) % M;
            long long b = (op + 1) % M;
            return (a * b) % M;
        }
        long long a = op % M;
        long long b = ((op + 1)/2) % M;
        return (a * b) % M;
    }
};