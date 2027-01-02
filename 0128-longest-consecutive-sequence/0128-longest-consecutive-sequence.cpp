class Solution {
public:
    int longestConsecutive(vector<int>& nums) {
        unordered_set<int> st(nums.begin(), nums.end());

        int longest = 0;  //as atleast 1 element will be there

        for(int it : st){
            if(st.find(it - 1) == st.end()){     //search for min than present
                int cnt = 1;
                int x = it;
                while(st.find(x + 1) != st.end()){   //greater element is present
                    cnt += 1;
                    x += 1; 
                }
                longest = max(longest, cnt);
            }
        }
        return longest;
    }
};