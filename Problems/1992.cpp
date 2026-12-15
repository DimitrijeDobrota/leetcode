class Solution {
public:
    std::vector<std::vector<int>> findFarmland(const std::vector<std::vector<int>>& land) {
        const int n = std::ssize(land);
        const int m = std::ssize(land[0]);

        std::vector<std::vector<int>> result;
        for (const auto i: std::views::iota(0, n)) {
            for (const auto j: std::views::iota(0, m)) {
                if (!land[i][j]) continue;
                if (i > 0 && land[i - 1][j]) continue;
                if (j > 0 && land[i][j - 1]) continue;

                auto k = i;
                auto l = j;

                while (l + 1 < m && land[k][l + 1]) l++;
                while (k + 1 < n && land[k + 1][l]) k++;
                result.push_back({i, j, k, l});
            }
        }

        return result;
    }
};