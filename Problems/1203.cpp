class Solution {
public:
    std::vector<int> sortItems(
        int n,
        int m,
        std::vector<int>& group, 
        const std::vector<std::vector<int>>& beforeItems)
    const {
        std::vector<std::vector<int>> group_items(m);
        for (auto&& [item, group_id]: group | std::views::enumerate) {
            if (group_id == -1) {
                group_items.emplace_back();
                group_id = m++;
            }
            group_items[group_id].emplace_back(item);
        }

        std::vector<int> item_indegree(n, 0);
        std::vector<std::vector<int>> item_after(n);

        std::vector<int> group_indegree(m, 0);
        std::vector<std::vector<int>> group_after(m);
        for (const auto& [item, prereq]: beforeItems | std::views::enumerate) {
            for (const auto before: prereq) {
                if (group[before] == group[item]) {
                    item_after[before].emplace_back(item);
                    item_indegree[item]++;
                } else {
                    group_after[group[before]].emplace_back(group[item]);
                    group_indegree[group[item]]++;
                }
            }
        }

        const auto top_sort = [](auto& stack, auto&& items, auto& count, const auto& after, auto action) {
            for (const auto item: items) {
                if (count[item] != 0) continue;
                stack.emplace_back(item);
            }
    
            std::size_t processed = 0;
            while (!std::empty(stack)) {
                const auto item = stack.back();
                stack.pop_back();
    
                if (!action(item)) return false;
                processed++;
    
                for (const auto next: after[item]) {
                    if (--count[next] != 0) continue;
                    stack.emplace_back(next);
                }
            }

            return processed == std::size(items);
        };

        std::vector<int> group_stack;
        std::vector<int> item_stack;
        std::vector<int> result;
        group_stack.reserve(m);
        item_stack.reserve(n);
        result.reserve(n);

        const auto success = top_sort(
            group_stack, std::views::iota(0, m), group_indegree, group_after,
            [&](const auto group_id) {
                return top_sort(
                    item_stack, group_items[group_id], item_indegree, item_after,
                    [&](const auto item) { 
                        result.emplace_back(item);
                        return true;
                    });
            });

        return success ? result : std::vector<int>{};
    }
};