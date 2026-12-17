class Solution {
public:
    typedef long long ll;

    string freeSlotFiller(ll required, int length){
        string str;
        for(int digit = 9; digit >= 2; digit--){
            while(required % digit == 0){
                str.push_back(digit + '0');
                required /= digit;
            }
        }

        while(str.length() < length){
            str.push_back('1');
        }
        // sort(begin(str), end(str));
        reverse(begin(str), end(str));

        return str;
    }
    string smallestNumber(string num, long long t) {
        int n = num.length();
        ll temp = t;

        for(int primeFact : {2, 3, 5, 7}){
            while(temp % primeFact == 0){
                temp /= primeFact;
            }
        }

        if(temp != 1){
            return "-1";
        }

        vector<ll> remainingFactor(n + 1, t);
        for(int i = 0; i < n; i++){
            int digit = num[i] - '0';

            if(digit == 0){
                break;
            }
            remainingFactor[i + 1] = remainingFactor[i]/gcd(remainingFactor[i], (ll)digit);
        }

        if(remainingFactor[n] == 1){  //input is the ans
            return num;
        }

        int zeroPos = num.find('0');
        int zeroIdx = n - 1;
        if(zeroPos != -1){
            zeroIdx = zeroPos;
        }

        for(int i = zeroIdx; i >= 0; i--){
            ll required = remainingFactor[i];
            int freeSlot = n - i - 1;

            for(int digit = (num[i] - '0') + 1; digit <= 9; digit++){
                ll furtherReq = required / gcd(required, (ll)digit);
                string requiredNum = freeSlotFiller(furtherReq, freeSlot);

                if(requiredNum.length() == freeSlot){
                    return num.substr(0, i) + char(digit + '0') + requiredNum;
                }
            }
        }
        return freeSlotFiller(t , n + 1);
    }
};