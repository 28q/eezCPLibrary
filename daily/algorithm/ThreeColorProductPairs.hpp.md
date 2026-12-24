---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_operations_multiset_04.cpp
    title: tests/sequence_operations_multiset_04.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeColorProductPairs.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeColorProductPairs.hpp
  bundledCode: "#line 2 \"daily/algorithm/ThreeColorProductPairs.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeColorProductPairs.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nnamespace maximum_three_color_pair_score_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace maximum_three_color_pair_score_detail\ninline std::uint64_t\
    \ maximum_three_color_pair_score(std::span<const std::uint32_t> red,\n       \
    \                                             std::span<const std::uint32_t> green,\n\
    \                                                    std::span<const std::uint32_t>\
    \ blue,\n                                                    std::size_t cell_limit\
    \ = 8000000) {\n    using namespace maximum_three_color_pair_score_detail;\n\n\
    \    check(red.size());\n    check(green.size());\n    check(blue.size());\n \
    \   std::size_t cells = 1;\n    for (auto s : {red.size(), green.size(), blue.size()})\
    \ {\n        if (s == std::numeric_limits<std::size_t>::max() || cells > cell_limit\
    \ / (s + 1))\n            throw std::length_error(\"three-color DP limit\");\n\
    \        cells *= s + 1;\n    }\n    std::vector<std::uint32_t> r(red.begin(),\
    \ red.end()), g(green.begin(), green.end()),\n        b(blue.begin(), blue.end());\n\
    \    std::sort(r.rbegin(), r.rend());\n    std::sort(g.rbegin(), g.rend());\n\
    \    std::sort(b.rbegin(), b.rend());\n    std::vector<U> dp(cells);\n    auto\
    \ at = [&](std::size_t i, std::size_t j, std::size_t k) -> U & {\n        return\
    \ dp[(i * (g.size() + 1) + j) * (b.size() + 1) + k];\n    };\n    auto gain =\
    \ [](U v, U x, U y) {\n        U w = x * y;\n        if (v > std::numeric_limits<U>::max()\
    \ - w)\n            throw std::overflow_error(\"pair-product score overflow\"\
    );\n        return v + w;\n    };\n    for (std::size_t i = r.size() + 1; i--\
    \ > 0;)\n        for (std::size_t j = g.size() + 1; j-- > 0;)\n            for\
    \ (std::size_t k = b.size() + 1; k-- > 0;) {\n                U &v = at(i, j,\
    \ k);\n                if (i < r.size() && j < g.size())\n                   \
    \ v = std::max(v, gain(at(i + 1, j + 1, k), r[i], g[j]));\n                if\
    \ (i < r.size() && k < b.size())\n                    v = std::max(v, gain(at(i\
    \ + 1, j, k + 1), r[i], b[k]));\n                if (j < g.size() && k < b.size())\n\
    \                    v = std::max(v, gain(at(i, j + 1, k + 1), g[j], b[k]));\n\
    \            }\n    return dp[0];\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeColorProductPairs.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeColorProductPairs.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nnamespace maximum_three_color_pair_score_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace maximum_three_color_pair_score_detail\ninline std::uint64_t\
    \ maximum_three_color_pair_score(std::span<const std::uint32_t> red,\n       \
    \                                             std::span<const std::uint32_t> green,\n\
    \                                                    std::span<const std::uint32_t>\
    \ blue,\n                                                    std::size_t cell_limit\
    \ = 8000000) {\n    using namespace maximum_three_color_pair_score_detail;\n\n\
    \    check(red.size());\n    check(green.size());\n    check(blue.size());\n \
    \   std::size_t cells = 1;\n    for (auto s : {red.size(), green.size(), blue.size()})\
    \ {\n        if (s == std::numeric_limits<std::size_t>::max() || cells > cell_limit\
    \ / (s + 1))\n            throw std::length_error(\"three-color DP limit\");\n\
    \        cells *= s + 1;\n    }\n    std::vector<std::uint32_t> r(red.begin(),\
    \ red.end()), g(green.begin(), green.end()),\n        b(blue.begin(), blue.end());\n\
    \    std::sort(r.rbegin(), r.rend());\n    std::sort(g.rbegin(), g.rend());\n\
    \    std::sort(b.rbegin(), b.rend());\n    std::vector<U> dp(cells);\n    auto\
    \ at = [&](std::size_t i, std::size_t j, std::size_t k) -> U & {\n        return\
    \ dp[(i * (g.size() + 1) + j) * (b.size() + 1) + k];\n    };\n    auto gain =\
    \ [](U v, U x, U y) {\n        U w = x * y;\n        if (v > std::numeric_limits<U>::max()\
    \ - w)\n            throw std::overflow_error(\"pair-product score overflow\"\
    );\n        return v + w;\n    };\n    for (std::size_t i = r.size() + 1; i--\
    \ > 0;)\n        for (std::size_t j = g.size() + 1; j-- > 0;)\n            for\
    \ (std::size_t k = b.size() + 1; k-- > 0;) {\n                U &v = at(i, j,\
    \ k);\n                if (i < r.size() && j < g.size())\n                   \
    \ v = std::max(v, gain(at(i + 1, j + 1, k), r[i], g[j]));\n                if\
    \ (i < r.size() && k < b.size())\n                    v = std::max(v, gain(at(i\
    \ + 1, j, k + 1), r[i], b[k]));\n                if (j < g.size() && k < b.size())\n\
    \                    v = std::max(v, gain(at(i, j + 1, k + 1), g[j], b[k]));\n\
    \            }\n    return dp[0];\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ThreeColorProductPairs.hpp
  requiredBy:
  - tests/sequence_operations_multiset_04.cpp
  timestamp: '2026-12-25 02:12:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ThreeColorProductPairs.hpp
layout: document
title: "\u7570\u306A\u308B 2 \u8272\u3092\u30DA\u30A2\u306B\u3057\u3066\u7A4D\u306E\
  \u548C\u3092\u6700\u5927\u5316\u3059\u308B"
---

非負整数の重みを持つ品が 3 色に分かれている。異色 2 品を取り除くと重みの積が得点になる。 得点総和の最大を求める。

## API

名前空間は `eez::daily`。`maximum_three_color_pair_score(red,green,blue,cell_limit=8000000)`。色別の個体が入力。DP 表が上限を超えれば `length_error`、最適値が 64 bit 超なら `overflow_error`。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/ThreeColorProductPairs.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(maximum_three_color_pair_score(A{2,4},A{3},A{5})==26);
}
~~~

## 正当性と計算量

各色を降順にする。ある組の使用前に同色のより大きい品が未使用なら置き換えて損しない。さらに残る全品で最も重い品 $a$ と、別色の最も重い品 $b$ を必ず組むのではなく、3 色対すべてを試す。最適解の使用品の中の最大 $a$ とその相手を考え、相手色の最大値を $b$ とする。$b$ が別の $c$ と組んでいても、元の相手と $c$ は異色であり、$a$ の方が $c$ 以上なら組み替えで積和は減らない。従って各色の先頭どうしを何らかの順で用いる最適解がある。

色別の個数を $R,G,B$ として時間・空間とも $O((R+1)(G+1)(B+1))$（各色の整列に別途 $O(N\log N)$ 時間）。
