class Solution {
  public:
    int lengthOfLongestSubsequence(const vector<int> &nums, int target) const {
        std::vector<int> dp(target + 1, 0);

        dp[0] = 1;
        for (const auto num : nums) {
            if (num > target) continue;
            for (const auto g : std::views::iota(num, target + 1) | std::views::reverse) {
                if (dp[g - num] == 0) continue;
                dp[g] = std::max(dp[g], 1 + dp[g - num]);
            }
        }

        return dp[target] - 1;
    }
};
