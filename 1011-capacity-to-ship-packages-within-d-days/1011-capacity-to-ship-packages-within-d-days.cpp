class Solution {
public:
    int canLoad(vector<int>& weights, int mid){
        int day = 1;
        int load = 0;
        for(int i =0;i<weights.size();i++){
            if(load + weights[i] > mid){
                day += 1;
                load = weights[i];
            }
            else{
                load += weights[i];
            }
        }
        return day;
    }
    int shipWithinDays(vector<int>& weights, int days) {
        int low = *max_element(weights.begin(),weights.end());
        int high = accumulate(weights.begin(),weights.end(),0);

        while(low <= high){
            int mid = low + (high - low)/2;
            if(canLoad(weights,mid) <= days){
                high = mid - 1;
            }
            else{
                low = mid + 1;
            }
        }
        return low;
    }
};
