class Solution {
  public:
    int firstMatchingIndex(std::string_view s) const {
        for (auto i = 0UZ, j = std::size(s) - 1; i <= j; i++, j--) {
            if (s[i] == s[j]) return i;
        }
        return -1;
    }
};
