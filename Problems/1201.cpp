class Solution {
  public:
    int nthUglyNumber(int n, long long a, long long b, long long c) const {
        const auto lab = std::lcm(a, b);
        const auto lac = std::lcm(a, c);
        const auto lbc = std::lcm(b, c);
        const auto labc = std::lcm(lab, c);

        auto count = [&](long long x) {
            return x / a + x / b + x / c - x / lab - x / lac - x / lbc + x / labc;
        };

        long long low = 1;
        long long high = 2'000'000'000LL;
        while (low < high) {
            const auto mid = low + (high - low) / 2;
            if (count(mid) >= n)
                high = mid;
            else
                low = mid + 1;
        }

        return low;
    }
};
