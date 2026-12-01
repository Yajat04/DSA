class Solution {
public:
    long long lcm(long long a, long long b) {
        return (a / gcd(a, b)) * b;
    }

    int nthUglyNumber(int n, int a, int b, int c) {
        long long ab = lcm(a, b);
        long long bc = lcm(b, c);
        long long ac = lcm(a, c);
        long long abc = lcm(ab, c);

        long long low = min(a, min(b, c)), high = 2e9; 
        //high given as per question, rather than taking largest * n
        //The n numbers must exist between 1 and some integer x(upper limit)
        while(low < high) {
            long long mid = low + (high - low) / 2;
            
            //We gonna count how many numbers in the range [1, mid] are divisible by at least one of a, b, or c.
            long long count = mid/a + mid/b + mid/c
                            - mid/ab - mid/bc - mid/ac
                            + mid/abc;
            //venn diag, principle of inclusion-exclusion
            //x/y gives nuber div by y in range 1 to x (gif)
            // we require that mid where count just becomes == n
            if(count >= n) high = mid; //if getting more than n numbers the we need to reduce mid
            else low = mid + 1;
        }

        return low;
    }
};