class Solution {
public:
    vector<int> toggleLightBulbs(vector<int>& bulbs) {
        int n = bulbs.size();
        vector<int> ans;

        for(int j = 0; j < n; j++){
            auto it = find(ans.begin(),ans.end(),bulbs[j]);
            if(it == ans.end()){
                ans.push_back(bulbs[j]);
            }
            else{
                ans.erase(it);
            }
        }
        sort(ans.begin(),ans.end());
        
        return ans;
    }
};