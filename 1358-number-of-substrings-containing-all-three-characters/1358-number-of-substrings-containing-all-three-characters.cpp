class Solution {
public:
    int numberOfSubstrings(string s) {
        int n = s.length(); 
        int i = 0;
        int ans = 0;
        int lastA = -1;
        int lastB = -1;
        int lastC = -1;

        while(i < n){
            if(s[i] == 'a'){
                lastA = i;
            }
            else if(s[i] == 'b'){
                lastB = i;
            }
            else{
                lastC = i;
            }

            ans = ans + min({lastA, lastB, lastC}) + 1; 
            i++;
        }
        return ans;
    }
};