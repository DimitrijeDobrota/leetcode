#include <Templates/Unin_Find.cpp>

class Solution {
  public:
    std::vector<bool> friendRequests(int n, const std::vector<std::vector<int>> &restrictions,
                                     const std::vector<std::vector<int>> &requests) const {
        UnionFind uf(n);
        std::vector<bool> result(std::size(requests), false);
        for (const auto &[idx, req] : requests | std::views::enumerate) {
            const auto a = uf.find(req[0]);
            const auto b = uf.find(req[1]);

            if (a == b) {
                result[idx] = true;
                continue;
            }

            bool allowed = true;
            for (const auto &rest : restrictions) {
                const auto x = uf.find(rest[0]);
                const auto y = uf.find(rest[1]);

                if ((x == a && y == b) || (x == b & y == a)) {
                    allowed = false;
                    break;
                }
            }

            if (allowed) {
                uf.join_roots(a, b);
                result[idx] = true;
            }
        }
        return result;
    }
};

class Solution {
  public:
    std::vector<bool> friendRequests(int n, const std::vector<std::vector<int>> &restrictions,
                                     const std::vector<std::vector<int>> &requests) const {

        UnionFind uf(n);
        std::vector<std::unordered_set<int>> blocked(n);

        for (const auto &rest : restrictions) {
            blocked[rest[0]].insert(rest[1]);
            blocked[rest[1]].insert(rest[0]);
        }

        std::vector<bool> result(std::size(requests), false);

        for (const auto &[idx, req] : requests | std::views::enumerate) {
            const auto a = uf.find(req[0]);
            const auto b = uf.find(req[1]);

            if (a == b) {
                result[idx] = true;
                continue;
            }

            if (blocked[a.index()].contains(b.index())) continue;

            const int root = uf.join_roots(a, b).root.index();
            const int absorbed = root == a.index() ? b.index() : a.index();

            for (const int neighbor : blocked[absorbed]) {
                blocked[neighbor].erase(absorbed);
                blocked[neighbor].insert(root);
                blocked[root].insert(neighbor);
            }
            blocked[absorbed].clear();

            result[idx] = true;
        }

        return result;
    }
};
