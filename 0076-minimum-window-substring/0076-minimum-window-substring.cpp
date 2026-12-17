class Solution {
public:
    string minWindow(string s, string t) {
        int m = s.length();
        int n = t.length();
         vector<int> hashmap(256, 0);

        for(int i = 0; i < n; i++){
            hashmap[t[i]]++;
        }

        int l = 0;
        int r = 0;
        int count = n;
        int minLen = INT_MAX;
        int stIdx = -1;

        while(r < m){
            if(hashmap[s[r]] > 0){
                count--;
            }
            hashmap[s[r]]--;
            r++;
            while(count == 0){
                if(r - l < minLen){
                    minLen = r - l;
                    stIdx = l;
                }
                hashmap[s[l]]++;
                if(hashmap[s[l]] > 0){
                    count++;
                }
                l++;
            }
            
        }
        return stIdx == -1 ? "" : s.substr(stIdx, minLen);
    }
};