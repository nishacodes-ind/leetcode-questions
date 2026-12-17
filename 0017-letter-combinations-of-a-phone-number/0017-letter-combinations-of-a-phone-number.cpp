class Solution {
public:
    void lettercomb(int idx, string digits, vector<string>& ans, unordered_map<char,string> mp, string temp){
        if(idx >= digits.length()){
            ans.push_back(temp);
            return;
        }
        char s = digits[idx];
        string str = mp[s];

        for(int i = 0; i < str.length(); i++){
            temp.push_back(str[i]);
            lettercomb(idx + 1, digits, ans, mp, temp);
            temp.pop_back();
        }

    }
    vector<string> letterCombinations(string digits) {
        vector<string> ans;
        unordered_map<char, string> mp;
        mp['2'] = "abc";
        mp['3'] = "def";
        mp['4'] = "ghi";
        mp['5'] = "jkl";
        mp['6'] = "mno";
        mp['7'] = "pqrs";
        mp['8'] = "tuv";
        mp['9'] = "wxyz";

        lettercomb(0, digits, ans, mp, "");

        return ans;
    }
};
