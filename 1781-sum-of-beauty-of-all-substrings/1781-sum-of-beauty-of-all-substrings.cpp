class Solution {
public:
    int getMin(int freq[]){
        int mini = INT_MAX;
        for(int i=0;i<26;i++){
            if(freq[i] != 0){
                mini = min(mini,freq[i]);
            }
        }
        return mini;
    }
    int getMax(int freq[]){
        int maxi = INT_MIN;
        for(int i=0;i<26;i++){
            if(freq[i] != 0){
                maxi = max(maxi,freq[i]);
            }
        }
        return maxi;
    }
    int beautySum(string s) {
        int n = s.length();
        int sum = 0;
        for(int i = 0; i < n; i++)
        {
            int freq[26] = {0};
            for(int j = i; j < n; j++){
                freq[s[j] - 'a']++;
                int res = getMax(freq) - getMin(freq);
                sum += res;
            }
        }
        return sum;
    }
};
