class Solution {
  public:
    string replaceDigits(string s) const {
        for (auto i = 0UZ; i < std::size(s); i += 2) {
            s[i + 1] = s[i] + s[i + 1] - '0';
        }
        return s;
    }
};
