class Solution {
  public:
    std::string resultingString(std::string_view s) const {
        std::string result;
        result.reserve(std::size(s));

        for (const auto chr : s) {
            if (std::empty(result) || std::abs((result.back() - chr) % 24) != 1)
                result.push_back(chr);
            else
                result.pop_back();
        }
        return result;
    }
};
