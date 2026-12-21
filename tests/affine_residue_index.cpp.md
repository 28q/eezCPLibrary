---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/math/AffineResidueIndex.hpp
    title: "\u4E00\u6B21\u5270\u4F59\u5217\u306E\u9806\u4F4D\u30FB\u6700\u5C0F\u5024"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 1 \"tests/affine_residue_index.cpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <cstdint>\n#include <limits>\n#include <numeric>\n\
    #include <random>\n#include <utility>\n#include <vector>\n#line 2 \"daily/math/AffineResidueIndex.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/math/AffineResidueIndex.hpp.html\n\
    // Exact order statistics of a finite affine sequence modulo a 64-bit integer.\n\
    \n#line 8 \"daily/math/AffineResidueIndex.hpp\"\n#include <optional>\n#include\
    \ <stdexcept>\n#line 11 \"daily/math/AffineResidueIndex.hpp\"\n\nnamespace eez::daily\
    \ {\n\nclass AffineResidueIndex {\npublic:\n    using Word = std::uint64_t;\n\
    \    struct Hit { Word value, index; };\n    struct Occurrence { Word first, period,\
    \ count; };\n\n    AffineResidueIndex(Word n, Word m, Word a, Word b)\n      \
    \  : n_(n), m_(m), a_(a), b_(b) {\n        if (m == 0) throw std::invalid_argument(\"\
    AffineResidueIndex: zero modulus\");\n        a_ %= m;\n        b_ %= m;\n   \
    \ }\n\n    [[nodiscard]] Word size() const { return n_; }\n\n    [[nodiscard]]\
    \ Word count_below(Word t) const {\n        if (t == 0 || n_ == 0) return 0;\n\
    \        if (t >= m_) return n_;\n        const Wide at_least = floor_sum(n_,\
    \ m_, a_, Wide(b_) + m_ - t)\n                            - floor_sum(n_, m_,\
    \ a_, b_);\n        return n_ - Word(at_least);\n    }\n\n    [[nodiscard]] std::optional<Occurrence>\
    \ occurrences(Word value) const {\n        if (n_ == 0 || value >= m_) return\
    \ std::nullopt;\n        const Word diff = sub_mod(value, b_, m_);\n        const\
    \ Word g = std::gcd(a_, m_);\n        if (diff % g != 0) return std::nullopt;\n\
    \        const Word p = m_ / g;\n        const Word first = p == 1 ? 0 : Word(Wide(diff\
    \ / g) * inverse(a_ / g, p) % p);\n        if (first >= n_) return std::nullopt;\n\
    \        return Occurrence{first, p, 1 + (n_ - 1 - first) / p};\n    }\n\n   \
    \ [[nodiscard]] std::optional<Hit> kth(Word k) const {\n        if (k >= n_) return\
    \ std::nullopt;\n        Word lo = 0, hi = m_ - 1;\n        while (lo < hi) {\n\
    \            const Word mid = lo + (hi - lo) / 2;\n            if (count_below(mid\
    \ + 1) > k) hi = mid;\n            else lo = mid + 1;\n        }\n        const\
    \ auto hit = *occurrences(lo);\n        return Hit{lo, hit.first + (k - count_below(lo))\
    \ * hit.period};\n    }\n\n    [[nodiscard]] std::optional<Word> minimum() const\
    \ {\n        if (n_ == 0) return std::nullopt;\n        Word n = n_, m = m_, a\
    \ = a_, b = b_, best = b_;\n        while (a != 0) {\n            if (a > m /\
    \ 2) {\n                b = Word((Wide(a) * (n - 1) + b) % m);\n             \
    \   a = m - a;\n            }\n            best = std::min(best, b);\n       \
    \     if (best == 0) break;\n            const Word wraps = Word((Wide(a) * (n\
    \ - 1) + b) / m);\n            if (wraps == 0) break;\n            // Just after\
    \ wrap k, the residue is (b - k*m) modulo a.\n            b = sub_mod(b % a, m\
    \ % a, a);\n            const Word next_a = sub_mod(0, m % a, a);\n          \
    \  n = wraps;\n            m = a;\n            a = next_a;\n        }\n      \
    \  return std::min(best, b);\n    }\n\nprivate:\n    using Wide = __uint128_t;\n\
    \    Word n_, m_, a_, b_;\n\n    static Word sub_mod(Word a, Word b, Word m) {\n\
    \        return a >= b ? a - b : m - (b - a);\n    }\n\n    static Word inverse(Word\
    \ a, Word m) {\n        Word r = m, s = a, u = 0, v = 1;\n        while (s !=\
    \ 0) {\n            const Word q = r / s;\n            const Word w = sub_mod(u,\
    \ Word(Wide(q) * v % m), m);\n            r %= s;\n            std::swap(r, s);\n\
    \            u = v;\n            v = w;\n        }\n        return u;\n    }\n\
    \n    static Wide floor_sum(Word n, Word m, Word a, Wide b) {\n        Wide ans\
    \ = 0;\n        while (true) {\n            // n is positive at every iteration\
    \ (the zero-quotient case returns below).\n            ans += Wide(n) * (n - 1)\
    \ / 2 * (a / m) + Wide(n) * (b / m);\n            a %= m;\n            b %= m;\n\
    \            const Wide y = Wide(a) * n + b;\n            if (y < m) return ans;\n\
    \            n = Word(y / m);\n            b = y % m;\n            std::swap(m,\
    \ a);\n        }\n    }\n};\n}  // namespace eez::daily\n#line 10 \"tests/affine_residue_index.cpp\"\
    \n\nusing Index = eez::daily::AffineResidueIndex;\nusing U = Index::Word;\nusing\
    \ W = __uint128_t;\n\nvoid verify(U n, U m, U a, U b, bool exhaustive) {\n   \
    \ const Index seq(n, m, a, b);\n    assert(seq.size() == n);\n    std::vector<std::pair<U,\
    \ U>> order;\n    for (U i = 0; i < n; ++i) order.emplace_back((W(a) * i + b)\
    \ % m, i);\n    std::sort(order.begin(), order.end());\n    assert(!seq.kth(n));\n\
    \    if (n == 0) assert(!seq.minimum());\n    else assert(seq.minimum() == order.front().first);\n\
    \    const auto compare = [&](U t) {\n        const auto lo = std::lower_bound(order.begin(),\
    \ order.end(), std::pair<U,U>{t, 0});\n        assert(seq.count_below(t) == U(lo\
    \ - order.begin()));\n        const auto hits = seq.occurrences(t);\n        if\
    \ (lo == order.end() || lo->first != t) assert(!hits);\n        else {\n     \
    \       const auto hi = std::upper_bound(order.begin(), order.end(),\n       \
    \         std::pair<U,U>{t, std::numeric_limits<U>::max()});\n            assert(hits\
    \ && hits->first == lo->second && hits->count == U(hi - lo));\n            assert(hits->period\
    \ == m / std::gcd(a, m));\n            for (auto it = lo; it != hi; ++it)\n  \
    \              assert(it->second == hits->first + hits->period * (it - lo));\n\
    \        }\n    };\n    compare(0);\n    compare(m);\n    if (exhaustive) for\
    \ (U t = 1; t < m; ++t) compare(t);\n    for (U i = 0; i < n; ++i) {\n       \
    \ if (!exhaustive) compare(order[i].first);\n        const auto hit = seq.kth(i);\n\
    \        assert(hit && hit->value == order[i].first && hit->index == order[i].second);\n\
    \    }\n}\n\nint main() {\n    constexpr U max = std::numeric_limits<U>::max();\n\
    \    std::uint64_t literal = 0;\n    for (U m = 1; m <= 25; ++m)\n        for\
    \ (U a = 0; a < m; ++a)\n            for (U b = 0; b < m; ++b)\n             \
    \   for (U n = 0; n <= m + 2; ++n, ++literal)\n                    verify(n, m,\
    \ a, b, true);\n    assert(literal == 122200);\n    std::mt19937_64 rng(1937);\n\
    \    for (int i = 0; i < 350; ++i) {\n        const U m = rng() | 1;\n       \
    \ verify(rng() % 32, m, rng(), rng(), false);\n    }\n    verify(20, max, max\
    \ - 1, 0, false);\n    verify(20, max, max / 2, max - 1, false);\n    const Index\
    \ reverse(max, max, max - 1, max - 1);\n    assert(reverse.minimum() == 0);\n\
    \    for (U x : {U(0), U(1), max / 2, max - 2, max - 1}) {\n        assert(reverse.count_below(x)\
    \ == x);\n        assert(reverse.kth(x)->index == max - 1 - x);\n        assert(reverse.occurrences(x)->count\
    \ == 1);\n    }\n    const Index constant(max, max, 0, max - 1);\n    assert(constant.count_below(max\
    \ - 1) == 0 && constant.count_below(max) == max);\n    assert(constant.kth(max\
    \ - 1)->index == max - 1);\n    assert(constant.occurrences(max - 1)->count ==\
    \ max);\n    const Index parity(max, 2, 1, 1);\n    assert(parity.count_below(1)\
    \ == max / 2);\n    assert(parity.kth(max - 1)->index == max - 1);\n    try {\n\
    \        (void)Index(0, 0, 0, 0);\n        assert(false);\n    } catch (const\
    \ std::invalid_argument&) {}\n}\n"
  code: "#include <algorithm>\n#include <cassert>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <random>\n#include <utility>\n#include <vector>\n\
    #include \"../daily/math/AffineResidueIndex.hpp\"\n\nusing Index = eez::daily::AffineResidueIndex;\n\
    using U = Index::Word;\nusing W = __uint128_t;\n\nvoid verify(U n, U m, U a, U\
    \ b, bool exhaustive) {\n    const Index seq(n, m, a, b);\n    assert(seq.size()\
    \ == n);\n    std::vector<std::pair<U, U>> order;\n    for (U i = 0; i < n; ++i)\
    \ order.emplace_back((W(a) * i + b) % m, i);\n    std::sort(order.begin(), order.end());\n\
    \    assert(!seq.kth(n));\n    if (n == 0) assert(!seq.minimum());\n    else assert(seq.minimum()\
    \ == order.front().first);\n    const auto compare = [&](U t) {\n        const\
    \ auto lo = std::lower_bound(order.begin(), order.end(), std::pair<U,U>{t, 0});\n\
    \        assert(seq.count_below(t) == U(lo - order.begin()));\n        const auto\
    \ hits = seq.occurrences(t);\n        if (lo == order.end() || lo->first != t)\
    \ assert(!hits);\n        else {\n            const auto hi = std::upper_bound(order.begin(),\
    \ order.end(),\n                std::pair<U,U>{t, std::numeric_limits<U>::max()});\n\
    \            assert(hits && hits->first == lo->second && hits->count == U(hi -\
    \ lo));\n            assert(hits->period == m / std::gcd(a, m));\n           \
    \ for (auto it = lo; it != hi; ++it)\n                assert(it->second == hits->first\
    \ + hits->period * (it - lo));\n        }\n    };\n    compare(0);\n    compare(m);\n\
    \    if (exhaustive) for (U t = 1; t < m; ++t) compare(t);\n    for (U i = 0;\
    \ i < n; ++i) {\n        if (!exhaustive) compare(order[i].first);\n        const\
    \ auto hit = seq.kth(i);\n        assert(hit && hit->value == order[i].first &&\
    \ hit->index == order[i].second);\n    }\n}\n\nint main() {\n    constexpr U max\
    \ = std::numeric_limits<U>::max();\n    std::uint64_t literal = 0;\n    for (U\
    \ m = 1; m <= 25; ++m)\n        for (U a = 0; a < m; ++a)\n            for (U\
    \ b = 0; b < m; ++b)\n                for (U n = 0; n <= m + 2; ++n, ++literal)\n\
    \                    verify(n, m, a, b, true);\n    assert(literal == 122200);\n\
    \    std::mt19937_64 rng(1937);\n    for (int i = 0; i < 350; ++i) {\n       \
    \ const U m = rng() | 1;\n        verify(rng() % 32, m, rng(), rng(), false);\n\
    \    }\n    verify(20, max, max - 1, 0, false);\n    verify(20, max, max / 2,\
    \ max - 1, false);\n    const Index reverse(max, max, max - 1, max - 1);\n   \
    \ assert(reverse.minimum() == 0);\n    for (U x : {U(0), U(1), max / 2, max -\
    \ 2, max - 1}) {\n        assert(reverse.count_below(x) == x);\n        assert(reverse.kth(x)->index\
    \ == max - 1 - x);\n        assert(reverse.occurrences(x)->count == 1);\n    }\n\
    \    const Index constant(max, max, 0, max - 1);\n    assert(constant.count_below(max\
    \ - 1) == 0 && constant.count_below(max) == max);\n    assert(constant.kth(max\
    \ - 1)->index == max - 1);\n    assert(constant.occurrences(max - 1)->count ==\
    \ max);\n    const Index parity(max, 2, 1, 1);\n    assert(parity.count_below(1)\
    \ == max / 2);\n    assert(parity.kth(max - 1)->index == max - 1);\n    try {\n\
    \        (void)Index(0, 0, 0, 0);\n        assert(false);\n    } catch (const\
    \ std::invalid_argument&) {}\n}\n"
  dependsOn:
  - daily/math/AffineResidueIndex.hpp
  isVerificationFile: false
  path: tests/affine_residue_index.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/affine_residue_index.cpp
layout: document
redirect_from:
- /library/tests/affine_residue_index.cpp
- /library/tests/affine_residue_index.cpp.html
title: tests/affine_residue_index.cpp
---
