class Solution {
public:
    vector<bool> transformStr(string s, vector<string>& strs) {
        int n = s.size();
        int allzero = 0;
        
        for(char c : s){
            if(c == '0'){
                allzero++;
            }
        }
        
        vector<int> zeropos;
        for(int i = 0; i < n; i++){
            if(s[i] == '0'){
                zeropos.push_back(i);
            }
        }

        vector<bool> ans;
        for(string t : strs){
            int known0 = 0;
            int question = 0;
            for(char c : t){
                if(c == '0'){
                    known0++;
                }
                else if(c == '?'){
                    question++;
                }
            }
            int need0 = allzero - known0;
            if(need0 < 0 || need0 > question){
                ans.push_back(false);
                continue;
            }
            for(int i = 0; i < n; i++){
                if(t[i] == '?'){
                    if(need0 > 0){
                        t[i] = '0';
                        need0--;
                    }
                    else{
                        t[i] = '1';
                    }
                }
            }

            vector<int> totalzeropos;
            for(int i = 0; i < n; i++){
                if(t[i] == '0'){
                    totalzeropos.push_back(i);
                }
            }
            bool ok = true;
            if(totalzeropos.size() != zeropos.size()){
                ans.push_back(false);
                continue;
            }
            for(int i = 0; i < allzero; i++){
                if(totalzeropos[i] > zeropos[i]){
                    ok = false;
                    break;
                }
            }
            ans.push_back(ok);
        }
        return ans;
    }
};