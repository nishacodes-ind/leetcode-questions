class Solution {
public:
    vector<int> findMissingElements(vector<int>& nums) {
        int minVal = *min_element(begin(nums), end(nums));
        int maxVal = *max_element(begin(nums), end(nums));

        vector<int> ans;
        unordered_set numSet(begin(nums), end(nums));

        for(int i = minVal; i <= maxVal; i++){
            if(numSet.find(i) == numSet.end()){
                ans.push_back(i);
            }
        }
        return ans;
    }
};