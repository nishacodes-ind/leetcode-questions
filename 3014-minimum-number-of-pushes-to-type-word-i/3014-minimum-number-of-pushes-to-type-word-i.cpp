class Solution {
public:
    int minimumPushes(string word) {
        vector<int> arr(26, 0);
        int result = 0;
        for(char &ch : word){
            arr[ch - 'a']++;
        }

        sort(begin(arr), end(arr), greater<int>()); //sort in descending

        for(int i = 0; i < 26; i++){
            int freq = arr[i];
            int press = (i / 8 + 1);
            result += press * freq;
        }
        return result;
    }
};