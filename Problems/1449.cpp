class Solution {
  public:
    std::string largestNumber(const std::vector<int> &cost, int target) const {
        std::vector<int> dp(target + 1, -1);
        dp[0] = 0;

        for (const auto digit : std::views::iota(1, 10)) {
            const auto price = cost[digit - 1];
            if (price > target) continue;

            for (const auto g : std::views::iota(price, target + 1)) {
                if (dp[g - price] == -1) continue;
                dp[g] = std::max(dp[g], dp[g - price] + 1);
            }
        }
        if (dp[target] == -1) return "0";

        std::string result;
        result.reserve(dp[target]);

        for (const auto digit : std::views::iota(1, 10) | std::views::reverse) {
            const auto price = cost[digit - 1];

            while (target >= price && dp[target - price] + 1 == dp[target]) {
                result += static_cast<char>('0' + digit);
                target -= price;
            }
        }

        return result;
    }
};
