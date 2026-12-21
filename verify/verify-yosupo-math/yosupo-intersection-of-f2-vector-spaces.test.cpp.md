---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/linear-algebra/AffineXorIntersection.hpp
    title: "XOR \u30A2\u30D5\u30A3\u30F3\u7A7A\u9593\u306E\u5171\u901A\u90E8\u5206\
      \u3068\u5206\u96E2\u8A3C\u660E"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/intersection_of_f2_vector_spaces
    links:
    - https://judge.yosupo.jp/problem/intersection_of_f2_vector_spaces
  bundledCode: "#line 1 \"verify/verify-yosupo-math/yosupo-intersection-of-f2-vector-spaces.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/intersection_of_f2_vector_spaces\"\
    \n#line 2 \"daily/linear-algebra/AffineXorIntersection.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/AffineXorIntersection.hpp.html\n\
    #include <array>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <span>\n#include <type_traits>\n#include <variant>\n#include\
    \ <vector>\n\nnamespace eez::daily {\n\ntemplate<class Word = std::uint64_t>\n\
    class AffineXorIntersection {\n    static_assert(std::is_integral_v<Word> && std::is_unsigned_v<Word>\
    \ && !std::is_same_v<Word, bool>);\n    static constexpr int width = std::numeric_limits<Word>::digits;\n\
    \    static_assert(width == 8 || width == 16 || width == 32 || width == 64);\n\
    \n    struct Row { Word value = 0, left = 0; };\n    std::array<Row, width> pivots_{};\n\
    \    std::vector<Word> directions_;\n\n    static Word bit(int i) { return Word(Word(1)\
    \ << i); }\n    static int head(Word x) { return std::bit_width(x) - 1; }\n\n\
    public:\n    struct Hit { Word origin; };\n    struct Disjoint { Word parity_mask;\
    \ };\n    using Answer = std::variant<Hit, Disjoint>;\n\n    AffineXorIntersection(std::span<const\
    \ Word> u, std::span<const Word> v) {\n        std::array<Word, width> intersection{};\n\
    \        const auto insert = [&](Row row) {\n            while (row.value) {\n\
    \                const int h = head(row.value);\n                if (!pivots_[h].value)\
    \ { pivots_[h] = row; return; }\n                row.value ^= pivots_[h].value;\n\
    \                row.left ^= pivots_[h].left;\n            }\n            // A\
    \ kernel relation of the combined generators yields a common direction.\n    \
    \        while (row.left) {\n                const int h = head(row.left);\n \
    \               if (!intersection[h]) { intersection[h] = row.left; return; }\n\
    \                row.left ^= intersection[h];\n            }\n        };\n   \
    \     for (Word x : u) insert({x, x});\n        for (Word x : v) insert({x, 0});\n\
    \        for (Word x : intersection) if (x) directions_.push_back(x);\n    }\n\
    \n    std::span<const Word> directions() const { return directions_; }\n\n   \
    \ Answer query(Word a, Word b) const {\n        Word residual = a ^ b, left =\
    \ 0;\n        for (int h = width; h-- > 0;) {\n            const auto& pivot =\
    \ pivots_[h];\n            if ((residual & bit(h)) && pivot.value) {\n       \
    \         residual ^= pivot.value;\n                left ^= pivot.left;\n    \
    \        }\n        }\n        if (!residual) return Hit{Word(a ^ left)};\n\n\
    \        // Pick a nonpivot residual bit, then satisfy pivot equations bottom-up.\n\
    \        const int r = std::countr_zero(residual);\n        Word mask = bit(r);\n\
    \        for (int h = r + 1; h < width; ++h)\n            if (std::popcount(Word(mask\
    \ & pivots_[h].value)) % 2) mask |= bit(h);\n        return Disjoint{mask};\n\
    \    }\n};\n\n} // namespace eez::daily\n#line 4 \"verify/verify-yosupo-math/yosupo-intersection-of-f2-vector-spaces.test.cpp\"\
    \n#include <iostream>\n#line 6 \"verify/verify-yosupo-math/yosupo-intersection-of-f2-vector-spaces.test.cpp\"\
    \n\nint main() {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    int cases;\n    if (!(std::cin >> cases)) return 0;\n    while (cases--)\
    \ {\n        int n, m;\n        std::cin >> n;\n        std::vector<std::uint32_t>\
    \ u(n);\n        for (auto& x : u) std::cin >> x;\n        std::cin >> m;\n  \
    \      std::vector<std::uint32_t> v(m);\n        for (auto& x : v) std::cin >>\
    \ x;\n        const eez::daily::AffineXorIntersection<std::uint32_t> index(u,\
    \ v);\n        const auto basis = index.directions();\n        std::cout << basis.size();\n\
    \        for (auto x : basis) std::cout << ' ' << x;\n        std::cout << '\\\
    n';\n    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/intersection_of_f2_vector_spaces\"\
    \n#include \"../../daily/linear-algebra/AffineXorIntersection.hpp\"\n#include\
    \ <cstdint>\n#include <iostream>\n#include <vector>\n\nint main() {\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    int cases;\n    if (!(std::cin >> cases)) return\
    \ 0;\n    while (cases--) {\n        int n, m;\n        std::cin >> n;\n     \
    \   std::vector<std::uint32_t> u(n);\n        for (auto& x : u) std::cin >> x;\n\
    \        std::cin >> m;\n        std::vector<std::uint32_t> v(m);\n        for\
    \ (auto& x : v) std::cin >> x;\n        const eez::daily::AffineXorIntersection<std::uint32_t>\
    \ index(u, v);\n        const auto basis = index.directions();\n        std::cout\
    \ << basis.size();\n        for (auto x : basis) std::cout << ' ' << x;\n    \
    \    std::cout << '\\n';\n    }\n}\n"
  dependsOn:
  - daily/linear-algebra/AffineXorIntersection.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-math/yosupo-intersection-of-f2-vector-spaces.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-math/yosupo-intersection-of-f2-vector-spaces.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-math/yosupo-intersection-of-f2-vector-spaces.test.cpp
- /verify/verify/verify-yosupo-math/yosupo-intersection-of-f2-vector-spaces.test.cpp.html
title: verify/verify-yosupo-math/yosupo-intersection-of-f2-vector-spaces.test.cpp
---
