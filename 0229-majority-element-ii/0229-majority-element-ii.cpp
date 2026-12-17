class Solution {
public:
    vector<int> majorityElement(vector<int>& nums) {
        int n = nums.size();
        int candidate1 = 0;
        int count1 = 0;
        int candidate2 = 0;
        int count2 = 0;

        for(int i=0;i<n;i++){
            if(nums[i] == candidate1){
                count1++;
            }
            else if(nums[i] == candidate2){
                count2++;
            }
            else if(count1 == 0){
                candidate1 = nums[i];
                count1++;
            }
            else if(count2 == 0){
                candidate2 = nums[i];
                count2++;
            }
            
            else{
                count1--;
                count2--;
            }
        }
        int cnt1 = 0;
        int cnt2 = 0;
        for(int i=0;i<n;i++){
            if(nums[i] == candidate1){
                cnt1++;
            }
            else if(nums[i] == candidate2){
                cnt2++;
            }
        }

        vector<int>ans;
        int limit = n/3;

        if(cnt1 > limit) ans.push_back(candidate1);
        if(cnt2 > limit) ans.push_back(candidate2);

        return ans;
    }
};
