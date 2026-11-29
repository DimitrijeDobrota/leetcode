class Solution {
  public:
    int closestCost(const std::vector<int> &baseCosts, const std::vector<int> &toppingCosts,
                    int target) const {
        const auto sum_top = std::ranges::fold_left(toppingCosts, 0, std::plus{});
        const auto max_base = std::ranges::max(baseCosts);
        const auto maxCost = std::max(target, max_base + 2 * sum_top);

        std::vector<int> dp(maxCost + 1, false);

        dp[0] = true;
        for (const auto topping : toppingCosts) {
            for (const auto time : std::views::iota(0, 2)) {
                for (const auto g : std::views::iota(topping, maxCost + 1) | std::views::reverse) {
                    if (!dp[g - topping]) continue;
                    dp[g] = true;
                }
            }
        }

        for (const auto g : std::views::iota(1, maxCost + 1) | std::views::reverse) {
            dp[g] = false;
            for (const auto base : baseCosts) {
                if (base > g || !dp[g - base]) continue;
                dp[g] = true;
                break;
            }
        }

        dp[0] = false;
        long result = std::ranges::min(baseCosts);
        for (const auto [cost, reachable] : dp | std::views::enumerate) {
            if (!reachable) continue;
            if (std::abs(cost - target) < std::abs(result - target)) result = cost;
            if (cost >= target) break;
        }
        return result;
    }
};

class Solution {
  public:
    int closestCost(const std::vector<int> &baseCosts, const std::vector<int> &toppingCosts,
                    int target) const {
        const auto sum_top = std::ranges::fold_left(toppingCosts, 0, std::plus{});
        const auto max_base = std::ranges::max(baseCosts);
        const auto maxCost = std::max(target, max_base + 2 * sum_top);

        const auto costLimit = (2 * 10 + 1 * 10'0000);
        std::bitset<costLimit> reachable;

        reachable[0] = true;
        for (const auto topping : toppingCosts) {
            for (const auto time : std::views::iota(0, 2)) {
                reachable |= reachable << topping;
            }
        }

        std::bitset<costLimit> next;
        for (const auto base : baseCosts) {
            next |= reachable << base;
        }
        reachable = std::move(next);

        long result = std::ranges::min(baseCosts);
        for (const auto cost : std::views::iota(1, maxCost + 1)) {
            if (!reachable[cost]) continue;
            if (std::abs(cost - target) < std::abs(result - target)) result = cost;
            if (cost >= target) break;
        }
        return result;
    }
};

class Solution {
  public:
    int closestCost(const std::vector<int> &baseCosts, const std::vector<int> &toppingCosts,
                    int target) const {
        std::vector<int> totals{0};
        totals.reserve(std::pow(3.0, std::size(toppingCosts)));

        for (const auto topping : toppingCosts) {
            for (const auto i : std::views::iota(0UZ, std::size(totals))) {
                const int previous = totals[i];
                totals.push_back(previous + topping);
                totals.push_back(previous + 2 * topping);
            }
        }
        std::ranges::sort(totals);

        int result = baseCosts[0];
        const auto consider = [&](int candidate) {
            const int distance = std::abs(candidate - target);
            const int bestDistance = std::abs(result - target);

            if (distance > bestDistance) return;
            if (distance == bestDistance && candidate >= result) return;

            result = candidate;
        };

        for (const auto base : baseCosts) {
            const auto pos = std::ranges::lower_bound(totals, target - base);

            if (pos != std::end(totals)) {
                consider(base + *pos);
            }

            if (pos != std::begin(totals)) {
                consider(base + *std::prev(pos));
            }
        }

        return result;
    }
};
