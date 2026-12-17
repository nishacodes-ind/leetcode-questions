class Solution {
public:
    int maximumLengthSubstring(string s) {
        int n = s.length();
        unordered_map<char, int> map;
        int res = 0;
        int i = 0;
        int j = 0;

        while(j < n){
            map[s[j]]++;

            while(map[s[j]] > 2){
                map[s[i]]--;
                i++;
            }
            res = max(res, j - i + 1);
            j++;
        }
        return res;
    }
};