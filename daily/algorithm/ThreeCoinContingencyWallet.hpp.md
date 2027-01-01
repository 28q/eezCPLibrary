---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_38.cpp
    title: tests/multiset_expansion_38.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_38_samples.cpp
    title: tests/multiset_expansion_38_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeCoinContingencyWallet.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeCoinContingencyWallet.hpp
  bundledCode: "#line 2 \"daily/algorithm/ThreeCoinContingencyWallet.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeCoinContingencyWallet.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n\nnamespace eez::daily {\ninline std::array<std::uint32_t, 3>\
    \ three_coin_contingency_wallet(std::span<const std::uint32_t> a) {\n    using\
    \ U = std::uint32_t;\n    std::array<U, 3> z{};\n    std::uint64_t best = std::numeric_limits<std::uint64_t>::max();\n\
    \    for (U x = 0; x < 3; ++x)\n        for (U y = 0; y < 3; ++y) {\n        \
    \    U maxneed = 0;\n            bool ok = true;\n            for (U p : a) {\n\
    \                U m = std::numeric_limits<U>::max();\n                for (U\
    \ i = 0; i <= x; ++i)\n                    for (U j = 0; j <= y; ++j) {\n    \
    \                    U v = i + 2 * j;\n                        if (v <= p && (p\
    \ - v) % 3 == 0)\n                            m = std::min(m, (p - v) / 3);\n\
    \                    }\n                if (m == std::numeric_limits<U>::max())\
    \ {\n                    ok = false;\n                    break;\n           \
    \     }\n                maxneed = std::max(maxneed, m);\n            }\n    \
    \        auto count = std::uint64_t(x) + y + maxneed;\n            if (ok && count\
    \ < best) {\n                best = count;\n                z = {x, y, maxneed};\n\
    \            }\n        }\n    return z;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeCoinContingencyWallet.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeCoinContingencyWallet.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n\nnamespace eez::daily {\ninline std::array<std::uint32_t, 3>\
    \ three_coin_contingency_wallet(std::span<const std::uint32_t> a) {\n    using\
    \ U = std::uint32_t;\n    std::array<U, 3> z{};\n    std::uint64_t best = std::numeric_limits<std::uint64_t>::max();\n\
    \    for (U x = 0; x < 3; ++x)\n        for (U y = 0; y < 3; ++y) {\n        \
    \    U maxneed = 0;\n            bool ok = true;\n            for (U p : a) {\n\
    \                U m = std::numeric_limits<U>::max();\n                for (U\
    \ i = 0; i <= x; ++i)\n                    for (U j = 0; j <= y; ++j) {\n    \
    \                    U v = i + 2 * j;\n                        if (v <= p && (p\
    \ - v) % 3 == 0)\n                            m = std::min(m, (p - v) / 3);\n\
    \                    }\n                if (m == std::numeric_limits<U>::max())\
    \ {\n                    ok = false;\n                    break;\n           \
    \     }\n                maxneed = std::max(maxneed, m);\n            }\n    \
    \        auto count = std::uint64_t(x) + y + maxneed;\n            if (ok && count\
    \ < best) {\n                best = count;\n                z = {x, y, maxneed};\n\
    \            }\n        }\n    return z;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ThreeCoinContingencyWallet.hpp
  requiredBy:
  - tests/multiset_expansion_38.cpp
  - tests/multiset_expansion_38_samples.cpp
  timestamp: '2026-12-28 18:17:03+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ThreeCoinContingencyWallet.hpp
layout: document
title: "\u5019\u88DC\u306E\u3069\u306E\u4E00\u4FA1\u683C\u3067\u3082\u3061\u3087\u3046\
  \u3069\u6255\u3048\u308B\u30011\u30FB2\u30FB3\u5186\u8CA8\u306E\u6700\u5C11\u679A\
  \u6570\u3092\u6C42\u3081\u308B"
---

価格候補が複数ある。実際に買うのはそのうち一つだけで、財布の硬貨の部分集合を使いお釣りなしで支払う。 どの候補にも対応する、1・2・3円貨の枚数内訳の一つを返す（総枚数最小）。

## API

`three_coin_contingency_wallet(prices)`。各価格は32ビット非負。空なら全て0。

~~~cpp
#include "daily/algorithm/ThreeCoinContingencyWallet.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{4,5,6};auto z=three_coin_contingency_wallet(a);assert(z[0]+z[1]+z[2]==3);
}
~~~

## 正当性と計算量

1円三枚は1円一枚＋2円一枚、2円三枚は1円一枚＋2円一枚＋3円一枚に替えても元の部分和を全て作れる。この置換は1・2円の総枚数を減らす。小額二種を高々二枚ずつ列挙し、価格ごとに必要な最少3円枚数の最大を取る。

時間 $O(N)$、空間 $O(1)$。
