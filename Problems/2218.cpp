class Solution {
public:
    int maxValueOfCoins(const std::vector<std::vector<int>>& piles, std::size_t k) const {
        std::vector<int> prev(k + 1, -1);
        prev[0] = 0;

        for (const auto& pile: piles) {
            auto dp = prev;
            
            int sum = 0;
            for (const auto take: std::views::iota(1UZ, std::min(k, std::size(pile)) + 1)) {
                sum += pile[take - 1];

                for (const auto g: std::views::iota(take, k + 1)) {
                    if (prev[g - take] == -1) continue;
                    dp[g] = std::max(dp[g], sum + prev[g - take]);
                }
            }

            prev.swap(dp);
        }

        return prev[k];
    }
};

class Solution {
public:
    int maxValueOfCoins(const std::vector<std::vector<int>>& piles, std::size_t k) const {
        std::vector<int> dp(k + 1, -1);

        dp[0] = 0;
        for (const auto& pile: piles) {
            for (const auto g: std::views::iota(1UZ, k + 1) | std::views::reverse) {
                int sum = 0;
                for (const auto take: std::views::iota(1UZ, std::min(g, std::size(pile)) + 1)) {
                    sum += pile[take - 1];
                    if (dp[g - take] == -1) continue;
        
                    dp[g] = std::max(dp[g], sum + dp[g - take]);
                }
            }
        }

        return dp[k];
    }
};