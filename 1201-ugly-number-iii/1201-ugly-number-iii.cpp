class Solution {
public:
    long long lcm(long long a, long long b) {
        return (a / gcd(a, b)) * b;
    }

    long long gcd(long long a, long long b) {
        while (b != 0) {
            long long temp = b;
            b = a % b;
            a = temp;
        }
        return a;
    }

    int nthUglyNumber(int n, int a, int b, int c) {

        long long ab = lcm(a, b);
        long long ac = lcm(a, c);
        long long bc = lcm(b, c);

        long long abc = lcm(ab, c);

        long long left = 1;
        long long right = 2000000000LL;

        while (left < right) {

            long long mid = left + (right - left) / 2;

            long long count = mid / a + mid / b + mid / c - mid / ab - mid / ac - mid / bc + mid / abc;

            if (count >= n) {
                right = mid;
            }
            else {
                left = mid + 1;
            }
        }

        return left;
    }
};
