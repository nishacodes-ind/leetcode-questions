class Solution {
public:
    bool sumGame(string num) {
        int n = num.length();
        int leftKsum = 0;
        int rightKsum = 0;

        int leftQCnt = 0;
        int rightQCnt = 0;

        for(int i = 0; i < n; i++){
            if(num[i] == '?'){
                if(i < n/2){
                    leftQCnt++;
                }
                else{
                    rightQCnt++;
                }
            }
            else{
                if(i < n/2){
                    leftKsum += num[i] - '0';
                }
                else{
                    rightKsum += num[i] - '0';
                }
            }
        }

        int totalQCnt = leftQCnt + rightQCnt;
        if(totalQCnt % 2 == 1){
            return true;
        }

        int left = 2*leftKsum + 9*leftQCnt;
        int right = 2*rightKsum + 9*rightQCnt;

        if(left == right){   //Bob wins
            return false;
        }

        return true;
    }
};