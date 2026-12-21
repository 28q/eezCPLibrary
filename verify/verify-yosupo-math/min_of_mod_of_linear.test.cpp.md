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
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/min_of_mod_of_linear
    links:
    - https://judge.yosupo.jp/problem/min_of_mod_of_linear
  bundledCode: "#line 1 \"verify/verify-yosupo-math/min_of_mod_of_linear.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/min_of_mod_of_linear\"\n#include\
    \ <iostream>\n#line 2 \"daily/math/AffineResidueIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/AffineResidueIndex.hpp.html\n\
    // Exact order statistics of a finite affine sequence modulo a 64-bit integer.\n\
    \n#include <algorithm>\n#include <cstdint>\n#include <numeric>\n#include <optional>\n\
    #include <stdexcept>\n#include <utility>\n\nnamespace eez::daily {\n\nclass AffineResidueIndex\
    \ {\npublic:\n    using Word = std::uint64_t;\n    struct Hit { Word value, index;\
    \ };\n    struct Occurrence { Word first, period, count; };\n\n    AffineResidueIndex(Word\
    \ n, Word m, Word a, Word b)\n        : n_(n), m_(m), a_(a), b_(b) {\n       \
    \ if (m == 0) throw std::invalid_argument(\"AffineResidueIndex: zero modulus\"\
    );\n        a_ %= m;\n        b_ %= m;\n    }\n\n    [[nodiscard]] Word size()\
    \ const { return n_; }\n\n    [[nodiscard]] Word count_below(Word t) const {\n\
    \        if (t == 0 || n_ == 0) return 0;\n        if (t >= m_) return n_;\n \
    \       const Wide at_least = floor_sum(n_, m_, a_, Wide(b_) + m_ - t)\n     \
    \                       - floor_sum(n_, m_, a_, b_);\n        return n_ - Word(at_least);\n\
    \    }\n\n    [[nodiscard]] std::optional<Occurrence> occurrences(Word value)\
    \ const {\n        if (n_ == 0 || value >= m_) return std::nullopt;\n        const\
    \ Word diff = sub_mod(value, b_, m_);\n        const Word g = std::gcd(a_, m_);\n\
    \        if (diff % g != 0) return std::nullopt;\n        const Word p = m_ /\
    \ g;\n        const Word first = p == 1 ? 0 : Word(Wide(diff / g) * inverse(a_\
    \ / g, p) % p);\n        if (first >= n_) return std::nullopt;\n        return\
    \ Occurrence{first, p, 1 + (n_ - 1 - first) / p};\n    }\n\n    [[nodiscard]]\
    \ std::optional<Hit> kth(Word k) const {\n        if (k >= n_) return std::nullopt;\n\
    \        Word lo = 0, hi = m_ - 1;\n        while (lo < hi) {\n            const\
    \ Word mid = lo + (hi - lo) / 2;\n            if (count_below(mid + 1) > k) hi\
    \ = mid;\n            else lo = mid + 1;\n        }\n        const auto hit =\
    \ *occurrences(lo);\n        return Hit{lo, hit.first + (k - count_below(lo))\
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
    \ a);\n        }\n    }\n};\n}  // namespace eez::daily\n#line 4 \"verify/verify-yosupo-math/min_of_mod_of_linear.test.cpp\"\
    \n\nint main() {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    int t;\n    if (!(std::cin >> t)) return 0;\n    while (t--) {\n        std::uint64_t\
    \ n, m, a, b;\n        std::cin >> n >> m >> a >> b;\n        std::cout << *eez::daily::AffineResidueIndex(n,\
    \ m, a, b).minimum() << '\\n';\n    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/min_of_mod_of_linear\"\n\
    #include <iostream>\n#include \"../../daily/math/AffineResidueIndex.hpp\"\n\n\
    int main() {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    int t;\n    if (!(std::cin >> t)) return 0;\n    while (t--) {\n        std::uint64_t\
    \ n, m, a, b;\n        std::cin >> n >> m >> a >> b;\n        std::cout << *eez::daily::AffineResidueIndex(n,\
    \ m, a, b).minimum() << '\\n';\n    }\n}\n"
  dependsOn:
  - daily/math/AffineResidueIndex.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-math/min_of_mod_of_linear.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-math/min_of_mod_of_linear.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-math/min_of_mod_of_linear.test.cpp
- /verify/verify/verify-yosupo-math/min_of_mod_of_linear.test.cpp.html
title: verify/verify-yosupo-math/min_of_mod_of_linear.test.cpp
---
