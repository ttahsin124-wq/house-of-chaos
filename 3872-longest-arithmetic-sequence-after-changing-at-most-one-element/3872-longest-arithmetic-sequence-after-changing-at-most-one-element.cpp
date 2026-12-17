
class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();

        vector<int> left(n, 1), right(n, 1);

        left[1] = 2;
        right[n - 2] = 2;

        for (int i = 2; i < n; i++) {
            if (nums[i] - nums[i - 1] == nums[i - 1] - nums[i - 2]) {
                left[i] = left[i - 1] + 1;
            } else {
                left[i] = 2;
            }
        }

        for (int i = n - 3; i >= 0; i--) {
            if (nums[i + 1] - nums[i] == nums[i + 2] - nums[i + 1]) {
                right[i] = right[i + 1] + 1;
            } else {
                right[i] = 2;
            }
        }

        int ans = 2;

        for (int i = 0; i < n; i++) {
            ans = max(ans, left[i]);
            ans = max(ans, right[i]);
        }

        ans = max(ans, right[1] + 1);
        ans = max(ans, left[n - 2] + 1);

        for (int i = 1; i < n - 1; i++) {
            int sum = nums[i - 1] + nums[i + 1];

            if (sum % 2 == 0) {
                int d = (nums[i + 1] - nums[i - 1]) / 2;

                int l = 1, r = 1;

                if (i >= 2 && nums[i - 1] - nums[i - 2] == d) {
                    l = left[i - 1];
                }

                if (i + 2 < n && nums[i + 2] - nums[i + 1] == d) {
                    r = right[i + 1];
                }

                ans = max(ans, l + r + 1);
            }

            ans = max(ans, left[i - 1] + 1);
            ans = max(ans, right[i + 1] + 1);
        }

        return min(ans, n);
    }
};
