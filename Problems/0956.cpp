class Solution {
public:
    int tallestBillboard(const std::vector<int>& rods) const {
        const auto sum = std::ranges::fold_left(rods, 0, std::plus{});
        const auto goal = sum / 2;

        std::vector<std::bitset<2501>> dp(goal + 1);

        int limit = 0;
        dp[0][0] = true;
        for (const auto rod: rods) {
            for (const auto left: std::views::iota(0, limit + 1) | std::views::reverse) {
                if (left + rod <= goal) dp[left + rod] |= dp[left];
                dp[left] |= dp[left] << rod;
            }
            limit = std::min(goal, limit + rod);
        }

        for (const auto len: std::views::iota(0, goal + 1) | std::views::reverse) {
            if (dp[len][len]) return len;
        }

        return 0;
    }
}

class Solution {
public:
    int tallestBillboard(const std::vector<int>& rods) const {
        const int sum = std::ranges::fold_left(rods, 0, std::plus{});
        std::vector<int> dp(2 * sum + 1, -1);

        dp[sum] = 0;
        int limit = 0;
        for (const auto rod: rods) {
            auto next = dp;

            for (const auto balance: std::views::iota(-limit, limit + 1)) {
                const int used = dp[sum + balance];
                if (used == -1) continue;

                auto& left = next[sum + balance + rod];
                left = std::max(left, used + rod);

                auto& right = next[sum + balance - rod];
                right = std::max(right, used + rod);
            }

            dp = std::move(next);
            limit += rod;
        }

        return dp[sum] / 2;
    }
};