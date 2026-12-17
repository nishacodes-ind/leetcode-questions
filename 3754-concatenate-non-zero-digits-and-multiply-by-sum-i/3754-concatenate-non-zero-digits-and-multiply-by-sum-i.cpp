class Solution {
public:
    long long sumAndMultiply(int n) {

        string str = to_string(n);   //Convert int to str
        string curr = "";

        for(int i = 0; i < str.length(); i++){   //remove zeros
            if(str[i] != '0'){
                curr += str[i];
            }
        }

        long long sum = 0;      //sum of curr
        for(char c : curr){
            sum += c - '0';
        }
        long long x;
        if(!curr.empty()){
            x = stoi(curr);
        }
        else{
            return 0;
        }
        
        return x * sum;
    }
};