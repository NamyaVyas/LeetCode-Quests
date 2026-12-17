
class Solution {
public:
    int longestArithmetic(vector<int>& nums) {

        int n = nums.size();

        vector<int> L(n, 2), R(n, 2);

        L[0] = 1;
        R[n - 1] = 1;

        // L[i] = longest arithmetic subarray ending at i
        for (int i = 2; i < n; i++) {

            if (nums[i] - nums[i - 1] ==
                nums[i - 1] - nums[i - 2]) {

                L[i] = L[i - 1] + 1;
            }
        }

        // R[i] = longest arithmetic subarray starting at i
        for (int i = n - 3; i >= 0; i--) {

            if (nums[i + 1] - nums[i] ==
                nums[i + 2] - nums[i + 1]) {

                R[i] = R[i + 1] + 1;
            }
        }

        int ans = 3;

        // Try replacing every possible element
        for (int i = 0; i < n; i++) {

            // Replace nums[i] and extend from left
            if (i > 0) {
                ans = max(ans, L[i - 1] + 1);
            }

            // Replace nums[i] and extend from right
            if (i + 1 < n) {
                ans = max(ans, R[i + 1] + 1);
            }

            // Replace nums[i] and connect both sides
            if (i > 0 && i < n - 1) {

                int sum = nums[i - 1] + nums[i + 1];

                if (sum % 2 == 0) {

                    int d = (nums[i + 1] - nums[i - 1]) / 2;

                    int cnt = 3;

                    if (i > 1 &&
                        nums[i - 1] - nums[i - 2] == d) {

                        cnt += L[i - 1] - 1;
                    }

                    if (i + 2 < n &&
                        nums[i + 2] - nums[i + 1] == d) {

                        cnt += R[i + 1] - 1;
                    }

                    ans = max(ans, cnt);
                }
            }
        }

        return ans;
    }
};
