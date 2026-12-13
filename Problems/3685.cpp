class Solution {
  public:
    std::vector<bool> subsequenceSumAfterCapping(std::vector<int> &nums, int k) const {
        const auto n = std::size(nums);
        std::ranges::sort(nums, std::greater{});

        std::vector<bool> result(n);
        std::bitset<4001> reachable(1);
        int pos = n - 1;

        for (const int x: std::views::iota(1UZ, n + 1)) {
            while (pos >= 0 && nums[pos] < x) {
                reachable |= reachable << nums[pos--];
            }

            const int limit = std::min(pos + 1, k / x);
            for (const auto count: std::views::iota(0, limit + 1)) {
                if (!reachable[k - count * x]) continue;
                result[x - 1] = true;
                break;
            }
        }

        return result;
    }
};
