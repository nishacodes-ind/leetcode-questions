class Solution {
public:
    int secondHighest(string s) {
        int secondLar = -1;
        int largest = -1;

        for(char ch : s){
            if(ch >= '0' && ch <= '9'){
                int digit = ch - '0';
                if(digit > largest){
                    secondLar = largest;
                    largest = digit;
                }
                if(digit < largest && digit > secondLar){
                    secondLar = digit;
                }
            }
        }
        return secondLar; 
    }
};