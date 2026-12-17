class Solution {
public:
    int uniqueXorTriplets(vector<int>& nums) {
       
        int n =nums.size();

        unordered_set<int> s1;
        unordered_set<int> s2;

        for(int i=0; i<n; i++){   //Pair XOR
            for(int j=i; j<n ; j++){
                s1.insert(nums[i] ^ nums[j]);
            }
        }
        
       
        for(int pairXor: s1){  //Triplets XOR
            for(int &num: nums){
                s2.insert(pairXor ^ num);
            }
        }

        return s2.size();
    }
};