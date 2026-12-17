class Solution {
public:
    int missingMultiple(vector<int>& nums, int k) {
        unordered_set<int> seen(begin(nums), end(nums));

        int multiple = k;
        while(true){
            if(seen.find(multiple) == seen.end()){
                return multiple;
            }
            multiple += k;
        }
    }
};