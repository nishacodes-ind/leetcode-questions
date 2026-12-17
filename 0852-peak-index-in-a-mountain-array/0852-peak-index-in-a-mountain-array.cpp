class Solution {
public:
    int peakIndexInMountainArray(vector<int>& arr) {
        int st = 0;
        int end = arr.size() - 1;

        while(st < end){
            int mid = st + (end - st) / 2;
            if(arr[mid] > arr[mid + 1]){
                end = mid;
            }
            else{
                st = mid + 1;
            }
        }
        //Eventually st == end (The peak Element)
        return st;
    }
};