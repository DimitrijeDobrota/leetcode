class Solution {
  public:
    int waysToReachTarget(int target, const std::vector<std::vector<int>> &types) const {
        static constexpr int mod = 1e9 + 7;
        std::vector<long long> dp(target + 1, 0);
        std::vector<long long> prev(target + 1, 0);

        prev[0] = 1;
        for (const auto type : types) {
            const auto count = type[0];

            for (const auto time : std::views::iota(0, count + 1)) {
                const auto mark = type[1] * time;
                if (mark > target) break;
                for (const auto g : std::views::iota(mark, target + 1)) {
                    dp[g] = (dp[g] + prev[g - mark]) % mod;
                }
            }
            std::swap(dp, prev);
            std::ranges::fill(dp, 0);
        }

        return prev[target];
    }
};

class Solution {
public:
    int waysToReachTarget(int target, const std::vector<std::vector<int>>& types) const {
        static constexpr int mod = 1e9 + 7;
        std::vector<long long> dp(target + 1, 0);

        dp[0] = 1;
        for (const auto type: types) {
            const auto count = type[0];
            const auto mark = type[1];

            for (const auto g: std::views::iota(1, target + 1) | std::views::reverse) {
                const auto limit = std::min(count, g / mark);
                for (const auto take: std::views::iota(1, limit + 1)) {
                    dp[g] = (dp[g] + dp[g - mark * take]) % mod;
                }
            }
        }

        return dp[target];
    }
};
