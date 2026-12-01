class Solution {
  public:
    int maxTotalReward(const std::vector<int> &rewardValues) const {
        const auto goal = 2 * std::ranges::max(rewardValues);
        const auto inf = std::numeric_limits<int>::max() / 4;
        std::vector<int> reachable(goal + 1, false);

        int result = 0;
        reachable[0] = true;
        for (const auto g : std::views::iota(0, goal + 1)) {
            for (const auto num : rewardValues) {
                if (num > g || !reachable[g - num]) continue;
                if (num <= g - num) continue;
                reachable[g] = true;
                result = g;
                break;
            }
        }

        return result;
    }
};
