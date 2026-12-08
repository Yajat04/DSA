class Solution { // M1 : Bin Search (To take buckets from 1 to #hamsters) +
                 //   3D dp (all possible bucket placement) +
                 //   validate ft (for each placement combination): TLE
    // M2: greedy

public:
    int minimumBuckets(string hamsters) {
        int n = hamsters.size();
        int ans = 0;
        for (int i = 0; i < n; i++) {
            if (hamsters[i] == 'H') {
                if (i == 0) {
                    if (i + 1 < n && hamsters[i + 1] == '.') {
                        hamsters[i + 1] = 'B';
                        ans++;
                    } else
                        return -1;
                }

                else if (i == n - 1) {
                    if (i - 1 >= 0) {
                        if (hamsters[i - 1] == 'B')
                            return ans;
                        else if (hamsters[i - 1] == '.')
                            return ans + 1;
                        else
                            return -1;
                    }
                    return -1;
                }

                else {
                    if (hamsters[i - 1] == 'B')
                        continue;
                    else if (hamsters[i + 1] == '.') {
                        hamsters[i + 1] = 'B';
                        ans++;
                    } else if (hamsters[i - 1] == '.') {
                        hamsters[i - 1] = 'B';
                        ans++;
                    } else
                        return -1;
                }
            }
        }

        return ans;
    }
};