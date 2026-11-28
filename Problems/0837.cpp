// TLE but simple to understand
//
class Solution {
public:
    double new21Game(int n, int k, int maxPts) const {
        if (k == 0) return 1.0;

        std::vector<double> dp(k + maxPts, 0.0);

        dp[0] = 1.0;
        for (const auto score: std::views::iota(0, k)) {
            const double contribution = dp[score] / maxPts;

            for (const auto card: std::views::iota(1, maxPts + 1)) {
                dp[score + card] += contribution;
            }
        }

        return std::ranges::fold_left(
            dp  | std::views::drop(k)
                | std::views::take(std::min(n, k + maxPts - 1) - k + 1),
            0.0,
            std::plus{}
        );
    }
};

class Solution {
public:
    double new21Game(int n, int k, int maxPts) const {
        if (k == 0) return 1.0;

        std::vector<double> dp(k + maxPts, 0.0);

        dp[0] = 1.0;
        double window = dp[0];
        for (const auto score: std::views::iota(1, k + maxPts)) {
            dp[score] = window / maxPts;

            if (score < k) {
                window += dp[score];
            }

            const int leaving = score - maxPts;
            if (leaving >= 0 && leaving < k) {
                window -= dp[leaving];
            }
        }

        return std::ranges::fold_left(
            dp | std::views::drop(k)
               | std::views::take(std::min(n, k + maxPts - 1) - k + 1),
            0.0,
            std::plus{}
        );
    }
};