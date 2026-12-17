class Solution {
public:
    bool isPalindrome(string partition){
        string str = partition;
        reverse(str.begin(), str.end());
        return str == partition;
    }
    void solve(string s, vector<vector<string>>& ans, vector<string> temp){
        if(s.length() == 0){
            ans.push_back(temp);
            return;
        }

        for(int i = 0; i < s.length(); i++){
            string partition = s.substr(0, i + 1);
            if(isPalindrome(partition)){
                temp.push_back(partition);
                solve(s.substr(i + 1), ans, temp);
                temp.pop_back();
            }
        }
    }
    vector<vector<string>> partition(string s) {
        vector<vector<string>> ans; 
        vector<string> temp;
        solve(s, ans, temp);
        return ans;
    }
};