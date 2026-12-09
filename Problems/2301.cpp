class Solution {
  public:
    bool matchReplacement(string_view s, string_view sub,
                          const std::vector<std::vector<char>> &mappings) const {
        static constexpr std::size_t size = 'z' - '0' + 1;
        std::array<std::array<bool, size>, size> lookup{};

        for (const auto &mapping : mappings) {
            lookup[mapping[0] - '0'][mapping[1] - '0'] = true;
        }

        for (const auto start : std::views::iota(0UZ, std::size(s) - std::size(sub) + 1)) {
            bool found = true;
            for (const auto idx : std::views::iota(0UZ, std::size(sub))) {
                if (sub[idx] == s[start + idx]) continue;
                if (!lookup[sub[idx] - '0'][s[start + idx] - '0']) {
                    found = false;
                    break;
                }
            }
            if (found) return true;
        }
        return false;
    }
};
