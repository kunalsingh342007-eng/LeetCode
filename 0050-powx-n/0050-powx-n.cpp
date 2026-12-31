class Solution {
public:
    double solve(double x, long long N) {
        if (N == 0) {
            return 1.0;
        }

        double half = solve(x, N / 2);
        double result = half * half;

        if (N % 2 != 0) {
            result *= x;
        }

        return result;
    }

    double myPow(double x, int n) {
        long long N = n;

        if (N < 0) {
            N = -N;
            double result = solve(x, N);
            return 1.0 / result;
        }

        return solve(x, N);
    }
};