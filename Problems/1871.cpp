class Solution {
  public:
    bool canReach(const std::string &s, int minJump, int maxJump) const {
        const int n = std::size(s);
        if (s[n - 1] != '0') return false;

        std::vector<int> reachable(n, 0);
        reachable[0] = 1;

        int count = 0;
        for (const auto idx : std::views::iota(minJump, n)) {
            count += reachable[idx - minJump];

            if (idx > maxJump) {
                count -= reachable[idx - maxJump - 1];
            }

            reachable[idx] = s[idx] == '0' && count > 0;
        }

        return reachable[n - 1] != 0;
    }
};
