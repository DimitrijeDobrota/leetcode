class Solution {
public:
    int combinationSum4(const std::vector<int>& nums, int target) const {
        static constexpr long long limit = std::numeric_limits<int>::max();
        std::vector<long long> dp(target + 1, 0);

        dp[0] = 1;
        for (const auto g: std::views::iota(1, target + 1)) {
            for (const auto num: nums) {
                if (num > g) continue;
                dp[g] = std::min(limit, dp[g] + dp[g - num]);
            }
        }

        return dp[target];
    }
};