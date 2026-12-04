class Solution {
  public:
    int minZeroArray(const std::vector<int> &nums, const std::vector<std::vector<int>> &queries) const {
        auto remaining = std::ranges::count_if(nums, std::identity{});
        if (!remaining) return 0;

        std::vector<std::bitset<1001>> reachable(std::size(nums), 1);
        for (const auto &[query_idx, query] : queries | std::views::enumerate) {
            for (const auto pos : std::views::iota(query[0], query[1] + 1)) {
                const auto num = nums[pos];
                if (reachable[pos][num] || query[2] > num) continue;
                reachable[pos] |= reachable[pos] << query[2];
                remaining -= reachable[pos][num];
            }
            if (!remaining) return query_idx + 1;
        }

        return -1;
    }
};
