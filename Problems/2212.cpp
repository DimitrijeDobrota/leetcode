class Solution {
public:
    const std::vector<int> maximumBobPoints(int numArrows, const std::vector<int>& aliceArrows) const {
        static constexpr auto inf = std::numeric_limits<int>::max() / 2;
        static constexpr int maxScore = 66;

        std::vector<std::vector<int>> take(12, std::vector(maxScore + 1, 0)); 
        std::vector<std::vector<int>> dp(12, std::vector(maxScore + 1, inf));

        dp[0][0] = 0;
        for (const auto section: std::views::iota(1, 12)) {
            dp[section] = dp[section - 1];
            const auto needed = aliceArrows[section] + 1;
            for (const auto score: std::views::iota(section, maxScore + 1)) {
                const auto used = dp[section - 1][score - section];
                if (used == inf) continue;

                const auto candid = used + needed;
                if (candid > numArrows) continue;
                if (candid >= dp[section][score]) continue;

                dp[section][score] = candid;
                take[section][score] = true;
            }
        }

        const auto pos = std::ranges::find_last_if(dp.back(), [&](int used) { return used <= numArrows; });
        int score = std::ranges::distance(dp.back().begin(), pos.begin());

        int remaining = numArrows;
        std::vector<int> result(12, 0);
        for (const auto section: std::views::iota(1, 12) | std::views::reverse) {
            if (!take[section][score]) continue;

            const int needed = aliceArrows[section] + 1;
            result[section] = needed;
            remaining -= needed;
            score -= section;
        }

        result[0] = remaining;
        return result;
    }
};