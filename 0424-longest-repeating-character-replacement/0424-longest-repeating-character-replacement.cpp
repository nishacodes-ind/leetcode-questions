class Solution {
public:
    int characterReplacement(string s, int k) {
        int n = s.length();
        int l = 0;
        int r = 0;
        int maxlen = 0;
        int maxfreq = 0;

        unordered_map<char,int> map;

        while(r < n){
            map[s[r]]++;
            maxfreq = max(maxfreq, map[s[r]]);
            int conversion = (r - l + 1) - maxfreq;
            if(conversion > k){
                map[s[l]]--;
                l++;
            }
            conversion = (r - l + 1) - maxfreq;
            if(conversion <= k){
                maxlen = max(maxlen, (r - l + 1));
            }
            r++;
        }
        return maxlen;
    }
};
