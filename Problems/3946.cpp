class Solution {
public:
    int maximumSaleItems(const std::vector<std::vector<int>>& items, int budget) const {
        const auto n = std::size(items);

        int max_factor = 1;
        std::array<int, 1501> count;
        std::ranges::fill(count, 0);
        for (const auto& item: items) {
            max_factor = std::max(max_factor, item[0]);
            count[item[0]]++;
        }

        std::array<int, 1501> bonus;
        std::ranges::fill(bonus, 0);
        for (const auto [factor, cnt]: count | std::views::enumerate) {
            if (cnt == 0) continue;
            for (auto crnt = factor; crnt <= max_factor; crnt += factor) {
                bonus[factor] += count[crnt];
            }
            bonus[factor]--;
        }

        std::vector<int> dp(budget + 1, 0);
        for (const auto i: std::views::iota(0UZ, n)) {
            const int factor = items[i][0];
            const int price = items[i][1];
            if (price > budget) continue;
        
            for (const auto b: std::views::iota(price, budget + 1) | std::views::reverse) {
                dp[b] = std::max(dp[b], dp[b - price] + bonus[factor] + 1);
            }
        
            for (const auto b: std::views::iota(price, budget + 1)) {
                dp[b] = std::max(dp[b], dp[b - price] + 1);
            }
        }
        
        return dp[budget];

    }
};