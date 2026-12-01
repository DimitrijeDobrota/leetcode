class Solution {
public:
    int maxSumDivThree(const std::vector<int>& nums) const {
        std::array<int, 3> dp{};

        for (const auto num: nums) {
            auto prev = dp;
            for (const auto mod: std::views::iota(0, 3)) {
                const auto next = num + prev[mod];
                auto& slot = dp[next % 3];
                slot = std::max(slot, next);
            }
        }

        return dp[0];
    }
};