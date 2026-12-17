class Solution {
public:
    int missingInteger(vector<int>& nums) {
        int n = nums.size();
        unordered_set<int> st(begin(nums),end(nums));

        int seq = nums[0];

        for(int i = 1; i < n; i++){
            if(nums[i] == nums[i - 1] + 1){
                seq += nums[i];
            }
            else{
                break;
            }
        }

        while(st.count(seq)){
            seq++;
        }
        return seq;
    }
};