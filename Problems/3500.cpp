class Solution {
  public:
    long long minimumCost(const std::vector<int> &nums, const std::vector<int> &costs, int k) const {
        const auto n = std::size(nums);

        std::vector<long long> prod(n + 1, 0), cost(n + 1, 0);
        for (const auto i : std::views::iota(0UZ, n)) {
            prod[i + 1] = prod[i] + nums[i];
            cost[i + 1] = cost[i] + costs[i];
        }

        const long long totalcost = cost[n];
        std::vector<long long> dp(n + 1, std::numeric_limits<long long>::max());

        dp[0] = 0;
        for (const auto r : std::views::iota(1UZ, n + 1)) {
            for (const auto l : std::views::iota(0UZ, r)) {
                long long cur = dp[l] + prod[r] * (cost[r] - cost[l]) + 1LL * k * (totalcost - cost[l]);
                dp[r] = min(dp[r], cur);
            }
        }

        return dp[n];
    }
};
