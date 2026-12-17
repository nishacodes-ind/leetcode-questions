class Solution {
public:
    int myAtoi(string s) {
        int n = s.length();
        int i = 0;

        while(i < n && s[i] == ' '){         //whitespace
            i++;
        }

        int sign = 1;                        //signedness
        if(i < n && (s[i] == '+' || s[i] == '-')){
            if(s[i] == '-'){
                sign = -1;
            }
            i++;
        }
        long long num = 0;
        while(i < n && isdigit(s[i])){
            int digit = s[i] - '0';
            num = (10 * num) + digit;

            if(num * sign < INT_MIN){
                return INT_MIN;
            }
            if(num * sign > INT_MAX){
                return INT_MAX;
            }
            i++;
        }
        return num * sign;

    }
};
