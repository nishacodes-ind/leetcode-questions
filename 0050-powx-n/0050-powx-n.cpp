class Solution {
public:

    double findpower(double x, long binform){
        if(binform == 0) return 1;
        double half = findpower(x, binform/2);
        double res = half * half;

        if(binform % 2 != 0){
            res = res * x;
        }
        
        return res;
    }
    double myPow(double x, int n) {
        if(x == 1) return 1.0;
        if(x == -1 && n % 2 == 0) return 1.0;
        if(x == -1 && n % 2 != 0) return -1.0;
        if(n == 0) return 1.0;
        if(n == 1) return x;

        long binform = n;
        if(binform < 0){
            x = 1 / x;
            binform = -binform;
        }

        return findpower(x,binform);
    }
};
