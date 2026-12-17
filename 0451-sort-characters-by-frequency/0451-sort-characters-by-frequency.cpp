class Solution {
public:
    typedef pair<char,int> P;
    string frequencySort(string s) {
        vector<P> vec(123);

        for(char ch : s){
            int freq = vec[ch].second;
            vec[ch] = {ch,freq + 1};
        }

        auto lambda = [&](P &p1,P &p2){
            return p1.second > p2.second;
        };
        sort(vec.begin(),vec.end(),lambda);

        string result = ""; 
        for(int i=0;i<=122;i++){
            int freq = vec[i].second;
            int ch = vec[i].first;
            string str = string(freq,ch);

            result += str;
        }
        return result;
    }
};
