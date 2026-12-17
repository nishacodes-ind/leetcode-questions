class Solution {
public:
    vector<long long> resultArray(vector<int>& nums, int k) {
        int n = nums.size();
        vector<long long> result(k, 0);
        vector<long long> prevCount(k, 0);

        for (int i = 0; i < n; i++) {
            vector<long long> currCount(k, 0);

            int currElementRemainder = nums[i] % k;
            currCount[currElementRemainder]++;

            for (int oldRem = 0; oldRem < k; oldRem++) {
                int newRemain = (int)((1LL * oldRem * nums[i]) % k);
                currCount[newRemain] += prevCount[oldRem];
            }

            prevCount = currCount;

            for (int x = 0; x < k; x++) {
                result[x] += prevCount[x];
            }
        }

        return result;
    }
};
