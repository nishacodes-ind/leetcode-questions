class Solution {
public:
    int lengthOfLongestSubstring(string s) {
        int n = s.length();
        int len = 0; 
        int maxlen = 0;
        int l = 0;
        int r = 0;

        unordered_map<char,int> map;

        while(r < n){
            if(map.find(s[r]) != map.end() && map[s[r]] >= l){
                l = map[s[r]] + 1;
            }
            len = r - l + 1;
            maxlen = max(maxlen, len);
            map[s[r]] = r;
            r++;
        }
        return maxlen;
    }
};
