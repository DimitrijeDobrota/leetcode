class Solution {
  public:
    int maximumSaleItems(const std::vector<std::vector<int>> &items, int budget) const {
        const auto n = std::size(items);

        int max_factor = 1;
        int cheapest = items[0][1];
        std::vector<int> count(n + 1, 0);
        for (const auto &item : items) {
            cheapest = std::min(cheapest, item[1]);
            max_factor = std::max(max_factor, item[0]);
            count[item[0]]++;
        }

        std::vector<int> gain(max_factor + 1, 0);
        for (const auto [factor, cnt] : count | std::views::enumerate) {
            if (cnt == 0) continue;
            for (auto crnt = factor; crnt <= max_factor; crnt += factor) {
                gain[factor] += count[crnt];
            }
            gain[factor] -= 1;
        }

        std::vector<int> indices(n);
        std::ranges::iota(indices, 0);
        const auto rejected = std::ranges::partition(indices, [&](const auto idx) {
            return gain[items[idx][0]] > 0 && items[idx][1] < 2 * cheapest && items[idx][1] <= budget;
        });

        const auto usefull = std::ranges::subrange(indices.begin(), rejected.begin());
        std::ranges::sort(usefull, {}, [&](const auto idx) { return items[idx][1]; });

        int result = 0;
        for (const auto idx : usefull) {
            const auto factor = items[idx][0];
            const auto price = items[idx][1];

            if (price >= 2 * cheapest) break;
            if (price > budget) break;

            const auto copies = std::min(gain[factor], budget / price);
            budget -= copies * price;
            result += 2 * copies;
        }

        result += budget / cheapest;
        return result;
    }
};
