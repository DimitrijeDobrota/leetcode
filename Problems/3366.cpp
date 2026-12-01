class Solution {
  public:
    int minArraySum(const std::vector<int> &nums, int k, int op1, int op2) const {
        static constexpr auto inf = std::numeric_limits<int>::max() / 2;
        std::array<std::array<int, 101>, 101> next{};
        std::array<std::array<int, 101>, 101> dp{};

        for (const auto num : nums) {
            const auto done_one = (num + 1) / 2;

            int done_both = inf;
            if (num >= k) {
                done_both = (num - k + 1) / 2;
            }
            if (done_one >= k) {
                done_both = std::min(done_both, done_one - k);
            }

            for (const auto one : std::views::iota(0, op1 + 1)) {
                for (const auto two : std::views::iota(0, op2 + 1)) {
                    auto &slot = next[one][two];
                    slot = dp[one][two] + num;

                    if (one > 0) slot = std::min(slot, dp[one - 1][two] + done_one);
                    if (two > 0 && num >= k) slot = std::min(slot, dp[one][two - 1] + num - k);
                    if (one > 0 && two > 0) slot = std::min(slot, dp[one - 1][two - 1] + done_both);
                }
            }

            std::memcpy(std::data(dp), std::data(next), sizeof(dp));
        }

        return dp[op1][op2];
    }
};

class Solution {
  public:
    int minArraySum(const std::vector<int> &nums, int k, int op1, int op2) const {
        static constexpr auto inf = std::numeric_limits<int>::max() / 2;
        std::array<std::array<int, 101>, 101> dp{};

        for (const auto num : nums) {
            const auto done_one = (num + 1) / 2;

            int done_both = inf;
            if (num >= k) {
                done_both = (num - k + 1) / 2;
            }
            if (done_one >= k) {
                done_both = std::min(done_both, done_one - k);
            }

            for (const auto one : std::views::iota(0, op1 + 1) | std::views::reverse) {
                for (const auto two : std::views::iota(0, op2 + 1) | std::views::reverse) {
                    auto &slot = dp[one][two];
                    slot += num;

                    if (one > 0) slot = std::min(slot, dp[one - 1][two] + done_one);
                    if (two > 0 && num >= k) slot = std::min(slot, dp[one][two - 1] + num - k);
                    if (one > 0 && two > 0) slot = std::min(slot, dp[one - 1][two - 1] + done_both);
                }
            }
        }

        return dp[op1][op2];
    }
};
