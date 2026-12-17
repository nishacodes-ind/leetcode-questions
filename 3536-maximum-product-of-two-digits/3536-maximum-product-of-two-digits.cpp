class Solution {
public:
    int maxProduct(int n) {
        string str = to_string(n);
        int firstmax = -1, secondmax = -1;
        for(char c : str){
            int digit = c - '0';
            if(digit > firstmax){
                secondmax = firstmax;
                firstmax = digit;
            }
            else if(digit > secondmax){
                secondmax = digit;
            }
        }
        return firstmax * secondmax;
    }
};