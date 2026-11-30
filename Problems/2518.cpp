// Almost TLE, use sliding window
//
class Solution {
  public:
    int countPartitions(const std::vector<int> &nums, int k) const {
        static constexpr int mod = 1e9 + 7;
        const auto sum = std::ranges::fold_left(nums, 0LL, std::plus{});
        if (sum < 2 * k) return 0;

        std::vector<int> dp(k + 1, 0);
        int total = 1;

        dp[0] = 1;
        for (const auto num : nums) {
            total = (2LL * total) % mod;
            if (num > k) continue;
            for (const auto g : std::views::iota(num, k + 1) | std::views::reverse) {
                dp[g] = (dp[g] + dp[g - num]) % mod;
            }
        }

        int invalid = 0;
        for (const auto ways : dp | std::views::take(k)) {
            invalid = (invalid + ways) % mod;
        }

        return (total - 2LL * invalid + mod) % mod;
    }
};
