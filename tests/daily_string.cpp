#include "../daily/string/Manacher.hpp"
#include "../daily/string/PrefixFunction.hpp"
#include "../daily/string/ZAlgorithm.hpp"
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

using namespace eez::daily;
using namespace std::literals;

template<class Seq>
bool pal(const Seq& s, std::size_t l, std::size_t r) {
    for (std::size_t k = 0; k < (r - l) / 2; ++k)
        if (!(s[l + k] == s[r - 1 - k])) return false;
    return true;
}

template<class Seq>
void compare(const Seq& s) {
    const std::size_t n = s.size();
    const auto pi = prefix_function(s), z = z_algorithm(s);
    const Manacher m(s);
    assert(pi.size() == n && z.size() == n && m.odd().size() == n && m.even().size() == n);
    for (std::size_t i = 0; i < n; ++i) {
        std::size_t want_pi = 0, want_z = 0, want_even = 0, want_odd = 0;
        for (std::size_t k = 1; k <= i; ++k) {
            bool same = true;
            for (std::size_t j = 0; j < k; ++j) same &= s[j] == s[i + 1 - k + j];
            if (same) want_pi = k;
        }
        while (i + want_z < n && s[want_z] == s[i + want_z]) ++want_z;
        for (std::size_t k = 1; k <= i && i + k <= n; ++k)
            if (pal(s, i - k, i + k)) want_even = k;
        for (std::size_t k = 1; k <= i + 1 && i + k <= n; ++k)
            if (pal(s, i + 1 - k, i + k)) want_odd = k;
        assert(pi[i] == want_pi && z[i] == want_z);
        assert(m.odd()[i] == want_odd && m.even()[i] == want_even);
    }
    std::pair<std::size_t, std::size_t> longest{0, 0};
    for (std::size_t l = 0; l <= n; ++l) {
        for (std::size_t r = l; r <= n; ++r) {
            const bool want = pal(s, l, r);
            assert(m.is_palindrome(l, r) == want);
            if (want && r - l > longest.second - longest.first) longest = {l, r};
        }
    }
    assert(m.longest() == longest);
}

int main() {
    for (std::size_t n = 0, total = 1; n <= 8; ++n, total *= 3) {
        for (std::size_t x = 0; x < total; ++x) {
            std::vector<int> a(n);
            std::size_t t = x;
            for (auto& v : a) { v = 100 * static_cast<int>(t % 3) - 100; t /= 3; }
            compare(a);
        }
    }
    std::vector<std::string> binary;
    for (std::size_t n = 0; n <= 7; ++n) {
        for (std::size_t x = 0; x < (1U << n); ++x) {
            std::string s(n, 'a');
            for (std::size_t i = 0; i < n; ++i) if ((x >> i) & 1) s[i] = 'b';
            binary.push_back(s);
        }
    }
    for (const auto& text : binary) {
        for (const auto& pattern : binary) {
            std::vector<std::size_t> expected;
            for (std::size_t i = 0; i + pattern.size() <= text.size(); ++i)
                if (text.compare(i, pattern.size(), pattern) == 0) expected.push_back(i);
            assert(kmp_occurrences(text, std::string_view(pattern)) == expected);
        }
    }
    const std::vector<char> bytes{'x', '\0', 'x', '\0', 'x'};
    compare(bytes);
    assert((kmp_occurrences(bytes, "x\0x"sv) == std::vector<std::size_t>{0, 2}));
    assert((Manacher("abab"sv).longest() == std::pair<std::size_t, std::size_t>{0, 3}));
    constexpr std::size_t n = 500000;
    const std::string same(n, 'a');
    const auto pi = prefix_function(same), z = z_algorithm(same);
    const Manacher m(same);
    for (std::size_t i = 0; i < n; ++i) {
        assert(pi[i] == i && z[i] == n - i);
        assert(m.odd()[i] == std::min(i + 1, n - i));
        assert(m.even()[i] == std::min(i, n - i));
    }
    const auto hits = kmp_occurrences(same, std::string(n / 2, 'a'));
    assert(hits.size() == n / 2 + 1);
    for (std::size_t i = 0; i < hits.size(); ++i) assert(hits[i] == i);
}
