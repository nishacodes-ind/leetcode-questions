class Solution {
public:
    unordered_set<string> st;
    vector<int> dp;          //memoization

    bool solve(int idx, string s){
        int n = s.length();
        if(idx == n){
            return true;
        }

        if(dp[idx] != -1){
            return dp[idx];
        }

        if(st.find(s) != st.end()){
            return true;
        }

        for(int l = 1; l <= n; l++){
            string temp = s.substr(idx, l);
            if(st.find(temp) != st.end() && solve(idx + l,s)){
                return true;
            }
        }

        return dp[idx] = false;

    }
    bool wordBreak(string s, vector<string>& wordDict) {
        for(string &word : wordDict){
            st.insert(word);
        }
        dp.assign(s.length(),-1);
        return solve(0,s);
    }
};