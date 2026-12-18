#include "../daily/string/NonOverlappingRepeat.hpp"
#include <cassert>
#include <cstdint>
#include <limits>
#include <random>
#include <string>
#include <vector>

using namespace eez::daily;

template<class Seq>
void check(const Seq& s, const SuffixIndex& index, bool descending) {
    const int n = index.size();
    for (int gap = 0; gap <= n + 1; ++gap) {
        NonOverlappingRepeat best{0, 0, 0};
        for (int i = 0; i < n; ++i) for (int j = i + 1; j < n; ++j) {
            int len = 0;
            while (j + len < n && len < j - i - gap && s[i + len] == s[j + len]) ++len;
            if (!len) continue;
            auto cmp = [&]() {
                for (int k = 0; k < len; ++k) if (s[i+k] != s[best.first+k])
                    return (s[i+k] < s[best.first+k]) != descending ? -1 : 1;
                return 0;
            };
            if (len > best.length || (len == best.length && cmp() < 0)) best = {i, j, len};
            else if (len == best.length && cmp() == 0) {
                best.first = std::min(best.first, i);
                best.second = std::max(best.second, j);
            }
        }
        const auto r = longest_nonoverlapping_repeat(index, gap);
        assert(bool(r) == (best.length != 0));
        if (r) assert(r->length == best.length && r->first == best.first && r->second == best.second);
    }
}
int main() {
    for (int n = 0; n <= 10; ++n) for (unsigned mask = 0; mask < (1U << n); ++mask) {
        std::string s(n, '\0');
        for (int i = 0; i < n; ++i) if ((mask >> i) & 1U) s[i] = static_cast<char>(255);
        const std::vector<unsigned char> bytes(s.begin(), s.end());
        check(bytes, SuffixIndex(s), false);
        check(bytes, SuffixIndex(s, true), true);
    }
    std::mt19937 rng(3380);
    for (int t = 0; t < 2500; ++t) {
        std::vector<std::int64_t> s(rng() % 32);
        for (auto& v : s) {
            v = (rng() % 4);
            if (v == 0) v = std::numeric_limits<std::int64_t>::min();
            if (v == 3) v = std::numeric_limits<std::int64_t>::max();
        }
        check(s, SuffixIndex(std::span(s)), false);
        check(s, SuffixIndex(std::span(s), true), true);
    }
    const auto r = longest_nonoverlapping_repeat(SuffixIndex(std::string(200003, 'x')), 3);
    assert(r && r->first == 0 && r->second == 100003 && r->length == 100000);
}
