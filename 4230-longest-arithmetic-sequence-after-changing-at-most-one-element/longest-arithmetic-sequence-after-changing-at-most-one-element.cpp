class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();
        vector<int> d(n, 0);
        for (int i = 1; i < n; i++)
            d[i] = nums[i] - nums[i - 1];

        // left[i]: longest arithmetic run ending at i
        // right[i]: longest arithmetic run starting at i
        vector<int> left(n, 1), right(n, 1);

        for (int i = 1; i < n; i++) {
            left[i] = 2;
            if (i >= 2 && d[i] == d[i - 1])
                left[i] = left[i - 1] + 1;
        }

        for (int i = n - 2; i >= 0; i--) {
            right[i] = 2;
            if (i + 2 < n && d[i + 1] == d[i + 2])
                right[i] = right[i + 1] + 1;
        }

        int ans = 2;
        for (int i = 0; i < n; i++) {
            // Change nums[i] to extend one side
            if (i >= 1)
                ans = max(ans, left[i - 1] + 1);
            if (i + 1 < n)
                ans = max(ans, right[i + 1] + 1);

            // Change nums[i] to join both sides
            if (i >= 1 && i + 1 < n) {
                int gap = nums[i + 1] - nums[i - 1];
                if (gap % 2 == 0) {
                    int diff = gap / 2;
                    int L = (i >= 2 && d[i - 1] == diff) ? left[i - 1] : 1;
                    int R = (i + 2 < n && d[i + 2] == diff) ? right[i + 1] : 1;
                    ans = max(ans, L + R + 1);
                }
            }
        }
        return ans;
    }
};