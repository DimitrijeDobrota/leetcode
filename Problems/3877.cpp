class Solution {
  public:
    int minRemovals(const std::vector<int> &nums, int target) const {
        const unsigned max = std::ranges::max(nums);
        const auto limit = std::bit_ceil(max + 1);
        if (limit <= target) return -1;

        std::vector<int> reach(limit, 0);

        reach[0] = 1;
        for (const auto num : nums) {
            std::vector<int> next = reach;
            for (const auto idx : std::views::iota(0UZ, limit)) {
                if (!reach[idx ^ num]) continue;
                next[idx] = std::max(next[idx], 1 + reach[idx ^ num]);
            }
            reach = std::move(next);
        }

        return reach[target] != 0 ? std::size(nums) - reach[target] + 1 : -1;
    }
};

class Solution {
  public:
    int minRemovals(const std::vector<int> &nums, int target) const {
        const unsigned max = std::ranges::max(nums);
        const auto limit = std::bit_ceil(max + 1);
        if (limit <= target) return -1;

        for (const auto n : nums)
            target ^= n;
        if (target == 0) return 0;

        const auto inf = std::size(nums) + 1;
        std::vector<int> reach(limit, inf);

        reach[0] = 0;
        for (const auto num : nums) {
            if (num == 0) continue;
            for (const auto idx : std::views::iota(0UZ, limit)) {
                const auto next = idx ^ num;
                if (idx >= next) continue;

                const auto a = reach[idx];
                const auto b = reach[next];

                reach[idx] = std::min(a, b + 1);
                reach[next] = std::min(b, a + 1);
            }
        }

        return reach[target] < inf ? reach[target] : -1;
    }
};
