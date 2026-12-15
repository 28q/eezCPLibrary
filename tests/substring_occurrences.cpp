#include "../daily/string/substring_occurrences.hpp"
#include <cassert>
#include <random>
#include <string>

using eez::daily::SubstringOccurrences;

void check(std::string_view s) {
    const SubstringOccurrences index(s);
    const int n = s.size();
    for (int a = 0; a < n; ++a) for (int b = a + 1; b <= n; ++b)
        for (int l = 0; l <= n; ++l) for (int r = l; r <= n; ++r) {
            std::vector<int> want;
            for (int p = l; p + b - a <= r; ++p)
                if (s.substr(a, b - a) == s.substr(p, b - a)) want.push_back(p);
            assert(index.count(a, b, l, r) == static_cast<int>(want.size()));
            for (int k = 0; k < static_cast<int>(want.size()); ++k)
                assert(index.kth(a, b, l, r, k) == want[k]);
            assert(!index.kth(a, b, l, r, want.size()));
            assert(!index.kth(a, b, l, r, -1));
        }
}

int main() {
    for (int n = 0; n <= 8; ++n) for (int mask = 0; mask < (1 << n); ++mask) {
        std::string s(n, '\0');
        for (int i = 0; i < n; ++i) if ((mask >> i) & 1) s[i] = char(255);
        check(s);
    }
    check("banana");
    std::mt19937 rng(1987);
    for (int t = 0; t < 500; ++t) {
        std::string s(1 + rng() % 16, '\0');
        const int alphabet = t % 3 == 0 ? 256 : 3;
        for (char& c : s) c = static_cast<char>(rng() % alphabet);
        check(s);
    }
    const int n = 120001;
    const SubstringOccurrences runs(std::string(n, 'x'));
    assert(runs.count(0, 4, 6, n - 7) == n - 16);
    assert(runs.kth(0, 4, 6, n - 7, 2) == 8);
    assert(runs.kth(0, 4, 6, n - 7, n - 17) == n - 11);
    assert(!runs.kth(0, 4, 6, n - 7, n - 16));
    assert(!runs.kth(0, 1, 0, n, std::numeric_limits<int>::max()));

    auto rejects = [](auto f) {
        try { f(); } catch (const std::invalid_argument&) { return; }
        assert(false);
    };
    const SubstringOccurrences empty("");
    rejects([&] { empty.count(0, 0, 0, 0); });
    rejects([&] { runs.count(-1, 1, 0, 1); });
    rejects([&] { runs.count(0, n + 1, 0, 1); });
    rejects([&] { runs.kth(0, 1, 3, 2, 0); });
    rejects([&] { runs.kth(0, 1, 0, n + 1, 0); });
}
