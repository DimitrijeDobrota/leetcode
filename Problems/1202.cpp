#include "../Templates/Union_Find.cpp"

class Solution {
public:
    std::string smallestStringWithSwaps(std::string_view s, std::vector<std::vector<int>>& pairs) {
        const auto n = std::size(s);
        UnionFind uf(n);
        for(const auto& p: pairs) uf.join(p[0], p[1]);

        std::vector<std::array<int, 26>> count(n);
        for (const auto [idx, chr]: s | std::views::enumerate) {
            count[uf.find(idx).index()][chr - 'a']++;
        }

        std::string result(std::size(s), '\0');
        std::vector<int> positions(n, 0);
        for (const auto idx: std::views::iota(0UZ, n)) {
            const auto root = uf.find(idx).index();

            auto& position = positions[root];
            auto& count = counts[root];

            while (count[position] == 0) position++;
            result[idx] = 'a' + position;
            count[position]--;
        }

        return result;
    }
};