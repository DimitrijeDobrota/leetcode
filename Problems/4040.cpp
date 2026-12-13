class Solution {
  public:
    int minOperations(const std::vector<int> &nums, int sum) const {
        static constexpr auto inf = std::numeric_limits<int>::max() / 4;
        std::vector<int> dp(sum + 1, inf);

        const auto refresh = [&](int g, int num, int iter) {
            if (g < num) return;
            dp[g] = std::min(dp[g], iter + dp[g - num]);
        };

        dp[0] = 0;
        for (const auto n : nums) {
            for (const auto g : std::views::iota(0, sum + 1) | std::views::reverse) {
                for (auto t = n, iter = 0; t > 0; t /= 2, iter++)
                    refresh(g, t, iter);
                for (auto t = n * 2, iter = 1; t <= g; t *= 2, iter++)
                    refresh(g, t, iter);
            }
        }

        return dp[sum] != inf ? dp[sum] : -1;
    }
};
