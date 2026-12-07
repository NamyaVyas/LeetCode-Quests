
class Solution {
public:
    int minimumBuckets(string hamsters) {
        int n = hamsters.size();
        int cnt = 0;

        for (int i = 0; i < n; i++) {

            if (hamsters[i] != 'H') continue;

            // Already fed by a bucket on either side
            if ((i > 0 && hamsters[i - 1] == 'B') ||
                (i + 1 < n && hamsters[i + 1] == 'B')) {
                continue;
            }

            // Prefer placing bucket on the right
            if (i + 1 < n && hamsters[i + 1] == '.') {
                hamsters[i + 1] = 'B';
                cnt++;
            }
            // Otherwise place it on the left
            else if (i > 0 && hamsters[i - 1] == '.') {
                hamsters[i - 1] = 'B';
                cnt++;
            }
            else {
                return -1;
            }
        }

        return cnt;
    }
};
