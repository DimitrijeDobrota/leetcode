class Solution {
public:
    std::vector<int> arrayChange(
        std::vector<int>& nums,
        const std::vector<std::vector<int>>& operations)
    const {
        std::unordered_map<int, int> mapping;
        mapping.reserve(std::size(nums));

        for (const auto [idx, num]: nums | std::views::enumerate) {
            mapping.emplace(num, idx);
        }

        for (const auto& op: operations) {
            auto node = mapping.extract(op[0]);
            nums[node.mapped()] = op[1];

            node.key() = op[1];
            mapping.insert(std::move(node));
        }

        return nums;
    }
};
