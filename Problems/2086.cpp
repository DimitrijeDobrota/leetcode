class Solution {
  public:
    int minimumBuckets(string_view hamsters) const {
        int result = 0;
        const auto n = std::size(hamsters);
        for (auto idx = 0UZ; idx < n; idx++) {
            if (hamsters[idx] != 'H') continue;

            if (idx + 1 != n && hamsters[idx + 1] == '.') {
                result++;
                idx += 2;
            } else if (idx != 0 && hamsters[idx - 1] == '.') {
                result++;
            } else {
                return -1;
            }
        }
        return result;
    }
};
