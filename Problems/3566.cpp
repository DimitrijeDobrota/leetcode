class Solution {
  public:
    bool checkEqualPartitions(const std::vector<int> &nums, long long target) const {
        auto right = target;
        auto left = target;

        for (const long long num : nums) {
            const auto fromLeft = std::gcd(left, num);
            left /= fromLeft;

            const auto remaining = num / fromLeft;
            if (right % remaining != 0) return false;
            right /= remaining;
        }

        if (left != 1 || right != 1) return false;

        std::vector<long long> candid;
        candid.reserve(1 << std::size(nums));

        for (const auto num : nums) {
            if (target % num != 0) return false;
            for (const auto idx : std::views::iota(0UZ, std::size(candid))) {
                const auto next = candid[idx] * num;
                if (next == target) return true;
                if (next > target) continue;
                candid.emplace_back(next);
            }
            candid.emplace_back(num);
        }

        return false;
    }
};
