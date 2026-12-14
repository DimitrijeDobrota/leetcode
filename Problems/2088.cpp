class Solution {
  public:
    int countPyramids(const std::vector<std::vector<int>> &grid) const {
        const auto n = std::size(grid);
        const auto m = std::size(grid[0]);

        if (n < 2 || m < 3) return 0;

        std::vector<int> left(m);
        std::vector<int> right(m);
        const auto count = [&](const auto i) {
            int count = 0;
            for (const auto j : std::views::iota(0UZ, m)) {
                left[j] = count;
                count = grid[i][j] == 1 ? count + 1 : 0;
            }

            count = 0;
            for (const auto j : std::views::iota(0UZ, m) | std::views::reverse) {
                right[j] = count;
                count = grid[i][j] == 1 ? count + 1 : 0;
            }
        };

        std::vector<int> up = grid[0];
        std::vector<int> down = grid[n - 1];

        int result = 0;
        for (const auto i : std::views::iota(1UZ, n)) {
            count(i);
            for (const auto j : std::views::iota(1UZ, m - 1)) {
                if (!grid[i][j]) {
                    up[j] = 0;
                    continue;
                }
                const auto above = up[j];
                const auto pyramids = std::min({left[j], right[j], above});
                up[j] = pyramids + 1;
                result += pyramids;
            }
        }

        for (const auto i : std::views::iota(0UZ, n - 1) | std::views::reverse) {
            count(i);
            for (const auto j : std::views::iota(1UZ, m - 1)) {
                if (!grid[i][j]) {
                    down[j] = 0;
                    continue;
                }
                const auto below = down[j];
                const auto pyramids = std::min({left[j], right[j], below});
                down[j] = pyramids + 1;
                result += pyramids;
            }
        }

        return result;
    }
};

class Solution {
  public:
    int countPyramids(const std::vector<std::vector<int>> &grid) const {
        const auto n = std::size(grid);
        const auto m = std::size(grid[0]);

        if (n < 2 || m < 3) return 0;

        std::vector<int> dp(m);
        const auto count = [&](auto &&rows) {
            std::ranges::copy(rows.front(), dp.begin());
            int total = 0;

            for (const auto &row : rows | std::views::drop(1)) {
                int left = dp[0];
                dp[0] = row[0];

                for (const auto j : std::views::iota(1UZ, m - 1)) {
                    const auto center = dp[j];
                    const auto right = dp[j + 1];

                    if (row[j] && center) {
                        const auto pyramids = std::min(left, right);
                        dp[j] = pyramids + 1;
                        total += pyramids;
                    } else {
                        dp[j] = row[j];
                    }

                    left = center;
                }

                dp[m - 1] = row[m - 1];
            }

            return total;
        };

        return count(grid) + count(grid | std::views::reverse);
    }
};
