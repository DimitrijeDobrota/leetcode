class Solution {
  public:
    int minimumAverageDifference(const std::vector<int> &nums) const {
        const auto n = std::size(nums);

        auto total = std::ranges::fold_left(nums, 0UZ, std::plus{});
        auto prefix = 0UZ;

        int result = 0;
        auto min = std::numeric_limits<std::int64_t>::max();
        for (const auto idx : std::views::iota(0UZ, n)) {
            prefix += nums[idx];

            auto left = prefix / (idx + 1);
            const auto right = idx + 1 < n ? (total - prefix) / (n - idx - 1) : 0;
            const auto diff = std::abs<std::int64_t>(left - right);

            if (diff < min) {
                result = idx;
                min = diff;
            }
        }

        return result;
    }
};
