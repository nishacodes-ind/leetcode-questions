class Solution {
public:
    bool canEat(vector<int>& piles, int mid, int h){
        long long perHour = 0;
        for(int i = 0; i < piles.size(); i++){
            perHour += piles[i]/mid;

            if(piles[i] % mid != 0){
                perHour++;
            }
        }
        return perHour <= h;
    }
    int minEatingSpeed(vector<int>& piles, int h) {
        int l = 1;
        int r = *max_element(piles.begin(),piles.end());

        while(l <= r){
            int mid = l + (r - l)/2;
            if(canEat(piles, mid, h)){
                r = mid - 1;
            }
            else{
                l = mid + 1;
            }
        }
        return l;                //she eats min l bananas per hour
    }
};
