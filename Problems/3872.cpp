class Solution {
  public:
    int longestArithmetic(const std::vector<int> &nums) const {
        const auto n = std::size(nums);
        if (n <= 3) return n;

        struct Run {
            std::size_t len = 0;
            int diff = 0;
        };
        std::array<Run, 3> prev{};

        auto len = 2UZ;
        auto result = 2UZ;
        int diff = nums[1] - nums[0];

        for (const auto idx : std::views::iota(2UZ, n + 1)) {
            if (idx < n && nums[idx] - nums[idx - 1] == diff) {
                ++len;
                continue;
            }

            const auto mid = idx - len;
            result = std::max(result, len + (len < n));

            // Replace nums[idx] to attach a single element on the right (e.g. [9,7,5,10,1])
            if (idx + 1 < n && nums[idx + 1] == nums[idx - 1] + 2 * diff) {
                result = std::max(result, len + 2);
            }

            // Replace nums[mid - 1] to bridge left (either 1 element or the run ending at mid - 2)
            if (mid >= 2 && nums[mid] - 2 * diff == nums[mid - 2]) {
                const auto leftLen =
                    (prev[1].len == 2 && prev[0].len > 0 && prev[0].diff == diff) ? prev[0].len : 1UZ;
                result = std::max(result, leftLen + 1 + len);
            }

            prev = {prev[1], prev[2], {len, diff}};

            if (idx < n) diff = nums[idx] - nums[idx - 1];
            len = 2;
        }

        return result;
    }
};
