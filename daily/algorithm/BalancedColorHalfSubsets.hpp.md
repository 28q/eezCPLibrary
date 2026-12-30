---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_operations_multiset_06.cpp
    title: tests/sequence_operations_multiset_06.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BalancedColorHalfSubsets.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BalancedColorHalfSubsets.hpp
  bundledCode: "#line 2 \"daily/algorithm/BalancedColorHalfSubsets.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BalancedColorHalfSubsets.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nnamespace equal_palette_half_selections_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace equal_palette_half_selections_detail\ninline std::uint64_t equal_palette_half_selections(std::span<const\
    \ std::uint32_t> counts,\n                                                   std::uint32_t\
    \ mod) {\n    using namespace equal_palette_half_selections_detail;\n\n    check(counts.size());\n\
    \    if (!mod)\n        throw std::invalid_argument(\"positive modulus required\"\
    );\n    U s = 0;\n    std::vector<unsigned> col;\n    for (auto c : counts)\n\
    \        if (c) {\n            s += c;\n            if (s > 60)\n            \
    \    throw std::length_error(\"at most 60 balls\");\n            col.push_back(c);\n\
    \        }\n    if (s % 2)\n        return 0;\n    unsigned D = col.size(), width\
    \ = 2 * D + 1, H = s / 2;\n    std::vector<std::vector<U>> bin(s + 1, std::vector<U>(s\
    \ + 1));\n    bin[0][0] = 1 % mod;\n    for (unsigned i = 1; i <= s; ++i)\n  \
    \      for (unsigned j = 0; j <= i; ++j)\n            bin[i][j] = ((j ? bin[i\
    \ - 1][j - 1] : 0) + bin[i - 1][j]) % mod;\n    std::vector<U> dp((H + 1) * width);\n\
    \    dp[D] = 1 % mod;\n    for (unsigned c : col) {\n        std::vector<U> nxt(dp.size());\n\
    \        for (unsigned a = 0; a <= H; ++a)\n            for (unsigned j = 0; j\
    \ < width; ++j)\n                if (U v = dp[a * width + j]) {\n            \
    \        for (unsigned t = 0; t <= c && a + t <= H; ++t) {\n                 \
    \       int u = int(j) + (t == c) - (t == 0);\n                        if (u >=\
    \ 0 && u < int(width)) {\n                            auto &cell = nxt[(a + t)\
    \ * width + unsigned(u)];\n                            cell = (cell + v * bin[c][t])\
    \ % mod;\n                        }\n                    }\n                }\n\
    \        dp.swap(nxt);\n    }\n    return dp[H * width + D];\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BalancedColorHalfSubsets.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BalancedColorHalfSubsets.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nnamespace equal_palette_half_selections_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace equal_palette_half_selections_detail\ninline std::uint64_t equal_palette_half_selections(std::span<const\
    \ std::uint32_t> counts,\n                                                   std::uint32_t\
    \ mod) {\n    using namespace equal_palette_half_selections_detail;\n\n    check(counts.size());\n\
    \    if (!mod)\n        throw std::invalid_argument(\"positive modulus required\"\
    );\n    U s = 0;\n    std::vector<unsigned> col;\n    for (auto c : counts)\n\
    \        if (c) {\n            s += c;\n            if (s > 60)\n            \
    \    throw std::length_error(\"at most 60 balls\");\n            col.push_back(c);\n\
    \        }\n    if (s % 2)\n        return 0;\n    unsigned D = col.size(), width\
    \ = 2 * D + 1, H = s / 2;\n    std::vector<std::vector<U>> bin(s + 1, std::vector<U>(s\
    \ + 1));\n    bin[0][0] = 1 % mod;\n    for (unsigned i = 1; i <= s; ++i)\n  \
    \      for (unsigned j = 0; j <= i; ++j)\n            bin[i][j] = ((j ? bin[i\
    \ - 1][j - 1] : 0) + bin[i - 1][j]) % mod;\n    std::vector<U> dp((H + 1) * width);\n\
    \    dp[D] = 1 % mod;\n    for (unsigned c : col) {\n        std::vector<U> nxt(dp.size());\n\
    \        for (unsigned a = 0; a <= H; ++a)\n            for (unsigned j = 0; j\
    \ < width; ++j)\n                if (U v = dp[a * width + j]) {\n            \
    \        for (unsigned t = 0; t <= c && a + t <= H; ++t) {\n                 \
    \       int u = int(j) + (t == c) - (t == 0);\n                        if (u >=\
    \ 0 && u < int(width)) {\n                            auto &cell = nxt[(a + t)\
    \ * width + unsigned(u)];\n                            cell = (cell + v * bin[c][t])\
    \ % mod;\n                        }\n                    }\n                }\n\
    \        dp.swap(nxt);\n    }\n    return dp[H * width + D];\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BalancedColorHalfSubsets.hpp
  requiredBy:
  - tests/sequence_operations_multiset_06.cpp
  timestamp: '2026-12-25 02:20:45+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BalancedColorHalfSubsets.hpp
layout: document
title: "\u7B49\u30B5\u30A4\u30BA\u5206\u5272\u3067\u4E21\u96C6\u5408\u306E\u7570\u306A\
  \u308B\u5024\u306E\u500B\u6570\u304C\u4E00\u81F4\u3059\u308B\u5206\u5272\u6570"
---

色別の個数が与えられる。個体を区別して半数を左袋、残りを右袋に入れ、両袋の種類数を等しくする。 選び方の数を与えた法で返す。

## API

名前空間は `eez::daily`。`equal_palette_half_selections(counts,mod)`。合計個数 $S\le60$（超過は `length_error`）、法は正。奇数個なら 0。左右は区別する。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/BalancedColorHalfSubsets.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(equal_palette_half_selections(A{2,2},97)==6);
}
~~~

## 正当性と計算量

ある色の $f$ 個のうち $x$ 個を左へ入れる方法は二項係数。$x=0$ のとき左右の種類数差は $-1$、$x=f$ は $+1$、他は変わらない（空の色は無視）。左側の品数と種類数差による DP を行い、品数が半数かつ差 0 のセルを取る。パスカル加算を使うので法が素数である必要はない。

正の色数 $D$、合計 $S>0$ として時間 $O(S^2 D)$、追加空間 $O(SD+S^2)$。別に入力全体を 1 回走査する。
