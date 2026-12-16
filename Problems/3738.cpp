class Solution {
  public:
    int longestSubarray(const std::vector<int> &nums) const {
        const auto n = std::size(nums);

        int prevNum = std::numeric_limits<int>::min();
        int prevLen = 0;
        int len = 1;

        int result = 1;
        for (const auto idx : std::views::iota(1UZ, n + 1)) {
            if (idx < n && nums[idx] >= nums[idx - 1]) {
                len++;
            }

            const auto mid = idx - len;
            result = std::max(result, len + (len < n));
            if (mid >= 2) {
                auto replacePrevEnd = nums[mid] >= nums[mid - 2];
                auto replaceCrntStart = len >= 2 && nums[mid + 1] >= nums[mid - 1];
                if (replacePrevEnd || replaceCrntStart) result = std::max(result, len + prevLen);
            }

            prevLen = len;
            len = 1;
        }

        return result;
    }
};
