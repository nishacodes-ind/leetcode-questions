class Solution {
public:
    string reverseWords(string s) {
        int n = s.length();
        reverse(s.begin(),s.end());         //reverse the entire string

        int start = 0;
        for(int end=0;end<=n;end++){         //reverse the substring
            if(end == n || s[end] == ' '){
                reverse(s.begin()+start,s.begin()+end);
                start = end + 1;
            }
            
        }
        string ans = "";
        int i = 0;
        while(i < n){
            while(i < n && s[i] == ' '){        //remove extra space
                i++;
            }
        
            if(i >= n)  break;

            if(!ans.empty()){                  //adds 1 space btw each word
                ans += ' ';
            }
            while(i < n && s[i] != ' '){
                ans += s[i];
                i++;
            }
        }
        return ans;
    }
};
