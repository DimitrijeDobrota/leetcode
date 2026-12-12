class Solution {
  public:
    long long maxProduct(const std::vector<int> &nums) const {
        std::array<long long, 2> choice;
        const auto magnitude = [](auto x) { return std::abs(x); };
        std::ranges::partial_sort_copy(nums, choice, std::greater{}, magnitude, magnitude);
        return std::abs(choice[0] * choice[1] * 100'000);
    }
};
