class Solution {
public:
    int removeCoveredIntervals(vector<vector<int>>& intervals) {
        auto lambda = [](vector<int>& vec1, vector<int>& vec2){
            if(vec1[0] == vec2[0]){
                return vec1[1] > vec2[1];
            }
            return vec1[0] < vec2[0];
        };

        sort(begin(intervals), end(intervals), lambda);

        int n = intervals.size();
        int presentIntervalsEnd = intervals[0][1];
        int count = 1;


        for(int i = 1; i < n; i++){
            if(presentIntervalsEnd >= intervals[i][1]){
                continue;
            }
            presentIntervalsEnd = intervals[i][1];
            count++;
        }
        return count;
    }
};