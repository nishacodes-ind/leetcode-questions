class Solution {
public:
    int uniqueXorTriplets(vector<int>& nums) {
        int n = nums.size();

        if(n < 3){
            return n;
        }

        int ans = 1;
        while(ans <= n){   // Find the smallest power of 2 greater than n
            ans *= 2;
        }

        return ans;   
    }
};