class Solution {
public:
    int M = 1e9 + 7;
    typedef long long ll;
    vector<int> sumAndMultiply(string s, vector<vector<int>>& queries) {
        int n = s.length();
        vector<ll> numberUpTo(n, 0);
        vector<ll> nonZeroCount(n, 0);
        vector<ll> digitSumUpTo(n, 0);
        vector<ll> pow10(n + 1, 0);

        pow10[0] = 1;
        for(int i = 1; i <= n; i++){
            pow10[i] = (pow10[i - 1] * 10) % M;
        }

        nonZeroCount[0] = (s[0] != '0') ? 1 : 0;
        for(int i = 1; i < n; i++){
            int digit = s[i] - '0';
            nonZeroCount[i] = (nonZeroCount[i - 1] + ((digit != 0) ? 1 : 0)) % M;
        }

        numberUpTo[0] = s[0] - '0';
        for(int i = 1; i < n; i++){
            int digit = s[i] - '0';
            if(digit != 0){
                numberUpTo[i] = ((numberUpTo[i - 1] * 10 ) + digit) % M;
            }
            else{
                numberUpTo[i] = numberUpTo[i - 1];
            }
        }

        digitSumUpTo[0] = s[0] - '0';
        for(int i = 1; i < n; i++){
            int digit = s[i] - '0';
             digitSumUpTo[i] =  (digitSumUpTo[i - 1] + digit) % M;  
        }

        int q = queries.size();
        vector<int> result(q);

        for(int i = 0; i < q; i++){
            int l = queries[i][0];
            int r = queries[i][1];

            ll sum = (digitSumUpTo[r] - ((l == 0) ? 0 : digitSumUpTo[l - 1]) + M) % M;
            int numbefore = ((l == 0) ? 0 : numberUpTo[l - 1]);
            int k = nonZeroCount[r] - ((l == 0) ? 0 : nonZeroCount[l - 1]);
            // ll x = numberUpTo[r] - numberUpTo[l - 1] * pow(10,k);
            ll x = (numberUpTo[r] - (numbefore * pow10[k] % M) + M) % M;  // +M as number can be -ive
            result[i] = (int) ((sum * x) % M);
        }
        return result;

    }
};