class Solution {
public:
    int numRollsToTarget(int n, int k, int target) const {
        static constexpr int mod = 1e9 + 7;

        std::vector<int> dp(target + 1, 0);
        std::vector<int> prev(target + 1, 0);

        prev[0] = 1;
        for (const auto dice: std::views::iota(0, n)) {
            for (const auto num: std::views::iota(1, k + 1)) {
                if (num > target) continue;
                for (const auto g: std::views::iota(num, target + 1)) {
                    dp[g] = (dp[g] + prev[g - num]) % mod;
                }
            }

            std::swap(prev, dp);
            std::ranges::fill(dp, 0);
        }

        return prev[target];
    }
};

class Solution {
public:
    int numRollsToTarget(int n, int k, int target) const {
        static constexpr int mod = 1e9 + 7;
        std::vector<int> dp(target + 1, 0);

        dp[0] = 1;
        for (const auto time: std::views::iota(0, n)) {
            for (const auto g: std::views::iota(1, target + 1) | std::views::reverse) {
                int ways = 0;
                for (const auto num: std::views::iota(1, std::min(k, g) + 1)) {
                    ways = (ways + dp[g - num]) % mod;
                }
                dp[g] = ways;
            }

            dp[0] = 0;
        }

        return dp[target];
    }
};

class Solution {
public:
    int numRollsToTarget(int n, int k, int target) const {
        static constexpr int mod = 1e9 + 7;

        std::vector<int> prev(target + 1, 0);
        std::vector<int> dp(target + 1, 0);
        prev[0] = 1;

        for (const auto dice: std::views::iota(0, n)) {
            long long window = 0;
            dp[0] = 0;

            for (int g = 1; g <= target; ++g) {
                window += prev[g - 1];

                if (g > k) {
                    window -= prev[g - k - 1];
                }

                window = (window + mod) % mod;
                dp[g] = window;
            }

            prev.swap(dp);
        }
        return prev[target];
    }
};