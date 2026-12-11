class Solution {
  public:
    bool canMakeSubsequence(std::string_view s, std::string_view t) const {
        if (std::size(s) > std::size(t)) return false;

        auto exact = 0UZ;
        auto changed = 0UZ;
        for (const auto chr : t) {
            if (changed < std::size(s) && chr == s[changed]) ++changed;

            if (exact < std::size(s)) {
                changed = std::max(changed, exact + 1);
                if (chr == s[exact]) ++exact;
            }

            if (changed == std::size(s)) return true;
        }
        return false;
    }
};
