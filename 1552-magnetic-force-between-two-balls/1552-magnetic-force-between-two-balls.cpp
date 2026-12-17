class Solution {
public:
    bool ispossible(vector<int>& pos, int m, int force){
        int prev = pos[0];
        int count = 1;

        for(int i=1;i<pos.size();i++){
            int curr = pos[i];
            if(curr - prev >= force){
                count++;
                prev = curr;
            }
        }
        return count >= m;
    }
    int maxDistance(vector<int>& pos, int m) {
        sort(pos.begin(),pos.end());
        int n = pos.size();
        int ans = 0;

        int low = 1;
        int high = pos[n - 1] - pos[0];

        while(low <= high){
            int mid = low + (high - low)/2;
            if(ispossible(pos,m,mid)){
                ans = mid;
                low = mid + 1;
            }
            else{
                high = mid - 1;
            }
        }
        return ans;
    }
};
