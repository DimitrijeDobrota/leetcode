class Solution {
  public:
    int numberOfWays(int n, int x) const {
        static constexpr int mod = 1e9 + 7;

        const auto exp = [](long long base, int exp) {
            int result = 1;
            while (exp > 0) {
                if (exp & 1) {
                    result = (result * base) % mod;
                }
                base = (base * base) % mod;
                exp >>= 1;
            }
            return result;
        };

        std::vector<int> dp(n + 1, 0);

        dp[0] = 1;
        for (const auto num : std::views::iota(1, n + 1)) {
            const auto power = exp(num, x);
            if (power > n) break;
            for (const auto g : std::views::iota(power, n + 1) | std::views::reverse) {
                dp[g] = (dp[g] + dp[g - power]) % mod;
            }
        }

        return dp[n];
    }
};
