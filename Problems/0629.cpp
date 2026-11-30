class Solution {
public:
    int kInversePairs(int n, int k) const {
        static constexpr int mod = 1e9 + 7;
        std::vector<std::vector<int>> dp(n + 1, std::vector(k + 1, 0));

        dp[0][0] = 1;
        for (const auto len: std::views::iota(1, n + 1)) {
            for (const auto pairs: std::views::iota(0, k + 1)) {
                const int limit = std::min(len - 1, pairs);
                for (const auto added: std::views::iota(0, limit + 1)) {
                    dp[len][pairs] = (dp[len][pairs] + dp[len - 1][pairs - added]) % mod;
                }
            }
        }

        return dp[n][k];
    }
};