class Solution {
  public:
    std::vector<int> findCoins(std::vector<int> &numWays) const {
        long long n = std::size(numWays);
        std::vector<int> result;

        for (const auto idx : std::views::iota(0LL, n)) {
            if (numWays[idx] == 0) continue;
            if (numWays[idx] != 1) return {};

            const auto coin = idx + 1;
            result.emplace_back(coin);
            for (const auto g : std::views::iota(coin, n) | std::views::reverse) {
                numWays[g] -= numWays[g - coin];
            }
            numWays[idx] = 0;
        }

        return result;
    }
};
