class Solution {
public:
    int maxArea(vector<int>& height) {
        int maxwater = 0;
        int currwater = 0;
        int low = 0;
        int high = height.size() - 1;

        while(low < high){
            int wt = high - low;
            int ht = min(height[low], height[high]);
            currwater = (wt * ht);
            maxwater = max(currwater, maxwater);

            if(height[low] < height[high]){
                low++;
            }
            else{
                high--;
            }
        }
        return maxwater;
    }
};



