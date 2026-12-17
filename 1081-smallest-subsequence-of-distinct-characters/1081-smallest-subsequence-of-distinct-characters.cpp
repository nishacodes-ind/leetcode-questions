class Solution {
public:
    string smallestSubsequence(string s) {
        int n = s.length();
        unordered_map<char,int> last;

        for(int i = 0; i < n; i++){
            last[s[i]] = i;
        }

        stack<char> st;
        unordered_set<char> vis;

        for(int i = 0; i < n; i++){
            char c = s[i];

            if(vis.count(c))
                continue;
            while(!st.empty() && st.top() > c && last[st.top()] > i){
                vis.erase(st.top());
                st.pop();
            }

            st.push(c);
            vis.insert(c);
        }
        string ans;
        while(!st.empty()){
            ans += st.top();
            st.pop();
        }
        reverse(ans.begin(), ans.end());
        return ans;
    }
};