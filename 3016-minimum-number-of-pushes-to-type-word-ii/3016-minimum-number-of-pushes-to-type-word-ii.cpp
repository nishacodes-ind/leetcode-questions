class Solution {
public:
    int minimumPushes(string word) {
        int result = 0;
        vector<int> arr(26, 0);

        for(char &ch : word){
            arr[ch - 'a']++;
        }

        sort(begin(arr), end(arr), greater<int>()); //sort in descending

        for(int i = 0; i < 26; i++){
            int freq = arr[i];
            int press = (i/8 + 1);
            result += freq * press;
        }
        return result;
    }
};