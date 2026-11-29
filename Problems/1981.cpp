class Solution {
  public:
    int minimizeTheDifference(const std::vector<std::vector<int>> &mat, int target) const {
        const auto max = mat | std::views::transform(std::ranges::max) | std::ranges::to<std::vector>();
        const auto sum = std::ranges::fold_left(max, 0, std::plus{});
        std::vector<int> dp(sum + 1, false);

        dp[0] = true;
        int limit = 0;
        for (const auto &[row, max] : std::ranges::views::zip(mat, max)) {
            limit += max;
            for (const auto g : std::views::iota(0, limit + 1) | std::views::reverse) {
                dp[g] = false;
                for (const auto value : row) {
                    if (value > g || !dp[g - value]) continue;
                    dp[g] = true;
                    break;
                }
            }
        }

        auto result = std::numeric_limits<int>::max();
        for (const int g : std::views::iota(1, sum + 1)) {
            if (!dp[g]) continue;
            result = std::min(result, std::abs(g - target));
        }
        return result;
    }
};

class Solution {
  public:
    int minimizeTheDifference(const std::vector<std::vector<int>> &mat, int target) const {
        static constexpr auto maxSum = 70 * 70;
        std::bitset<maxSum + 1> reachable;

        reachable[0] = true;
        for (const auto &row : mat) {
            std::bitset<maxSum + 1> next;
            for (const auto value : row) {
                next |= reachable << value;
            }
            reachable = std::move(next);
        }

        auto result = std::numeric_limits<int>::max();
        for (const int g : std::views::iota(1, maxSum + 1)) {
            if (!reachable[g]) continue;
            result = std::min(result, std::abs(g - target));
        }
        return result;
    }
};
