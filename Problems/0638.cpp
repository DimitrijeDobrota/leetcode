class Solution {
public:
    int shoppingOffers(
        const std::vector<int>& prices,
        const std::vector<std::vector<int>>& specials,
        const std::vector<int>& needs
    ) const {
        const auto n = needs.size();

        std::vector<int> stride(n);
        int stateCount = 1;
        int result = 0;

        for (const auto item: std::views::iota(0UZ, n)) {
            stride[item] = stateCount;
            stateCount *= needs[item] + 1;
            result += needs[item] * prices[item];
        }

        std::vector<std::pair<int, int>> offers;

        for (const auto& [idx, special]: specials | std::views::enumerate) {
            const auto fits = std::ranges::all_of(
                std::views::iota(0UZ, n),
                [&](auto item) { return special[item] <= needs[item]; }
            );
            if (!fits) continue;

            const auto regular = std::ranges::fold_left(
                std::views::zip_transform(std::multiplies{}, special, prices),
                0, std::plus{}
            ); 

            if (special[n] >= regular) continue;

            const auto offset = std::ranges::fold_left(
                std::views::zip_transform(std::multiplies{}, special, stride),
                0, std::plus{}
            ); 

            offers.emplace_back(idx, offset);
        }

        static constexpr int inf = std::numeric_limits<int>::max() / 4;

        // Offers decrease the state index, so process larger states first.
        std::priority_queue<int> pending;
        std::vector<int> dp(stateCount, inf);

        const int start = stateCount - 1;
        dp[start] = 0;
        pending.push(start);

        std::vector<int> remaining(n);

        while (!pending.empty()) {
            const int state = pending.top();
            pending.pop();

            const int spent = dp[state];
            if (spent >= result) continue;

            std::ranges::transform(
                stride, needs, std::begin(remaining),
                [state](int step, int need) { return (state / step) % (need + 1); }
            );

            const int finish = std::ranges::fold_left(
                std::views::zip_transform(std::multiplies{}, remaining, prices),
                spent, std::plus{}
            );
            result = std::min(result, finish);

            for (const auto& [idx, offset]: offers) {
                const int candidate = spent + specials[idx][n];
                if (candidate >= result) continue;

                const auto fits = std::ranges::all_of(
                    std::views::zip_transform(std::less_equal{}, specials[idx], remaining),
                    std::identity{}
                );
                if (!fits) continue;

                const int next = state - offset;
                if (candidate >= dp[next]) continue;

                if (dp[next] == inf) pending.push(next);
                dp[next] = candidate;
            }
        }

        return result;
    }
};