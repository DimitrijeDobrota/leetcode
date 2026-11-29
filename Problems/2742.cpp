class Solution {
public:
    int paintWalls(const std::vector<int>& costs, const std::vector<int>& times) const {
        const int goal = std::size(costs);
        std::vector<int> dp(goal + 1, std::numeric_limits<int>::max() / 4);

        dp[0] = 0;
        for (const auto [cost, time]: std::views::zip(costs, times)) {
            for (const auto g: std::views::iota(1, goal + 1) | std::views::reverse) {
                const auto remaining = std::max(0, g - time - 1);
                dp[g] = std::min(dp[g], cost + dp[remaining]);
            }
        }

        return dp[goal];
    }
};