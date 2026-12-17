class Solution {
public:

    void generateStr(int n, string temp, int last, vector<string>& result){
        if(n == 0){
            result.push_back(temp);
            return;
        }
        if(last != 0){
            generateStr(n - 1, temp + '1', 1, result);
            generateStr(n - 1, temp + '0', 0, result);
        }
        else{
            generateStr(n - 1, temp + '1', 1, result);
        }
    }
    vector<string> validStrings(int n) {
        vector<string> result;
        generateStr(n, "", 1, result);
        return result;
    }
};