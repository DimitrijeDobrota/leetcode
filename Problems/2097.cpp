class Solution {
public:
    std::vector<std::vector<int>> validArrangement(
        const std::vector<std::vector<int>>& pairs
    ) const {
        std::unordered_map<int, std::vector<int>> adj;
        std::unordered_map<int, int> balance;

        for (const auto& pair : pairs) {
            adj[pair[0]].push_back(pair[1]);
            ++balance[pair[0]];
            --balance[pair[1]];
        }

        int root = pairs[0][0];
        for (const auto& [vertex, degree] : balance) {
            if (degree != 1) continue;
            root = vertex;
            break;
        }

        std::vector<int> stack{root};
        std::vector<int> path;

        path.reserve(std::size(pairs) + 1);
        while (!std::empty(stack)) {
            const int vertex = stack.back();
            auto& edges = adj[vertex];

            if (!std::empty(edges)) {
                const int next = edges.back();
                edges.pop_back();
                stack.push_back(next);
            } else {
                path.push_back(vertex);
                stack.pop_back();
            }
        }

        std::ranges::reverse(path);

        std::vector<std::vector<int>> result;
        result.reserve(std::size(path));

        for (const auto i: std::views::iota(1UZ, std::size(path))) {
            result.push_back({path[i - 1], path[i]});
        }

        return result;
    }
};
