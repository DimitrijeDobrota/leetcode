class Solution {
public:
    int profitableSchemes(int n, int minProfit, const std::vector<int>& group, const std::vector<int>& profit) const {
        static constexpr int mod = 1e9 + 7;
        const auto sum = std::ranges::fold_left(profit, 0, std::plus{});
        if (sum < minProfit) return 0;
        if (sum == minProfit) return 1;

        std::vector<std::vector<int>> dp(n + 1, std::vector(sum + 1, 0));

        dp[0][0] = 1;
        for (const auto [group, profit]: std::views::zip(group, profit)) {
            if (group > n) continue;
            for (const auto g: std::views::iota(profit, sum + 1) | std::views::reverse) {
                for (const auto e: std::views::iota(group, n + 1) | std::views::reverse) {
                    dp[e][g] = (dp[e][g] + dp[e - group][g - profit]) % mod;
                }
            }
        }

        int result = 0;
        for (const auto size: std::views::iota(0, n + 1)) {
            for (const auto value: std::views::iota(minProfit, sum + 1)) {
                result = (result + dp[size][value]) % mod;
            }
        }

        return result;
    }
};

class Solution {
public:
    int profitableSchemes(int n, int minProfit, const std::vector<int>& group, const std::vector<int>& profit) const {
        static constexpr int mod = 1e9 + 7;
        std::vector<std::vector<int>> dp(n + 1, std::vector(minProfit + 1, 0));

        dp[0][0] = 1;
        for (const auto [group, profit]: std::views::zip(group, profit)) {
            if (group > n) continue;
            for (const auto g: std::views::iota(0, minProfit + 1) | std::views::reverse) {
                const auto remaining = std::max(0, g - profit);
                for (const auto e: std::views::iota(group, n + 1) | std::views::reverse) {
                    dp[e][g] = (dp[e][g] + dp[e - group][remaining]) % mod;
                }
            }
        }

        int result = 0;
        for (const auto size: std::views::iota(0, n + 1)) {
            result = (result + dp[size][minProfit]) % mod;
        }

        return result;
    }
};