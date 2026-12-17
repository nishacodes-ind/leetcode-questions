class Solution {
public:
    double findMaxAverage(vector<int>& nums, int k) {
        int sum = 0;
        for(int i = 0; i < k; i++){
            sum += nums[i];
        }
        int maxsum = sum;

        int stidx = 0;
        int endidx = k;
        while(endidx < nums.size()){
            sum -= nums[stidx];
            stidx++;

            sum += nums[endidx];
            endidx++;

            maxsum = max(sum, maxsum);
        }
        return (double)maxsum/k;
    }
};