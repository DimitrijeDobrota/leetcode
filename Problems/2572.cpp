class Solution {
  public:
    int squareFreeSubsets(const std::vector<int> &nums) const {
        static constexpr int mod = 1e9 + 7;
        static constexpr std::array primes = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29};
        static constexpr auto states = 1 << std::size(primes);

        std::array<int, 31> count{};
        for (const auto n : nums)
            count[n]++;

        std::array<long long, states> dp{};

        dp[0] = 1;
        for (const auto num : std::views::iota(2, 31)) {
            if (count[num] == 0) continue;

            int mask = 0;
            bool squareFree = true;
            for (const auto [idx, prime] : primes | std::views::enumerate) {
                if (num % (prime * prime) == 0) {
                    squareFree = false;
                    break;
                }
                if (num % prime == 0) mask |= 1 << idx;
            }
            if (!squareFree) continue;

            for (const auto state : std::views::iota(0, states) | std::views::reverse) {
                if ((state & mask) != 0) continue;
                dp[state | mask] = (dp[state | mask] + dp[state] * count[num]) % mod;
            }
        }

        long long result = 0;
        for (const auto n : dp)
            result = (result + n) % mod;
        for (const auto n : std::views::iota(0, count[1]))
            result = (result * 2) % mod;
        return (result + mod - 1) % mod;
    }
};
