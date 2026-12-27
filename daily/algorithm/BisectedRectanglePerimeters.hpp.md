---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_18.cpp
    title: tests/multiset_expansion_18.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_18_samples.cpp
    title: tests/multiset_expansion_18_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BisectedRectanglePerimeters.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BisectedRectanglePerimeters.hpp
  bundledCode: "#line 2 \"daily/algorithm/BisectedRectanglePerimeters.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BisectedRectanglePerimeters.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <cstddef>\n#include <cstdint>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\ninline std::optional<long double>\n\
    bisected_rectangle_perimeters(std::span<const std::pair<std::uint32_t, std::uint32_t>>\
    \ rect,\n                              long double cap) {\n    if (!std::isfinite(cap)\
    \ || cap < 0 || rect.size() > 100000)\n        throw std::invalid_argument(\"\
    finite nonnegative cap and <=100000 rectangles\");\n    std::size_t s = 0;\n \
    \   std::uint64_t base = 0;\n    for (auto [w, h] : rect) {\n        auto x =\
    \ std::min(w, h);\n        if (!x || x > 2000000 - s)\n            throw std::invalid_argument(\"\
    positive sides and short-side sum <=2e6\");\n        s += x;\n        base +=\
    \ 2 * (std::uint64_t(w) + h);\n    }\n    if (base > cap)\n        return std::nullopt;\n\
    \    std::vector<long double> dp(s + 1, -1);\n    dp[0] = 0;\n    std::size_t\
    \ used = 0;\n    for (auto [w, h] : rect) {\n        auto x = std::min(w, h);\n\
    \        auto y = std::hypot(static_cast<long double>(w), static_cast<long double>(h));\n\
    \        for (std::size_t j = used + 1; j-- > 0;)\n            if (dp[j] >= 0)\n\
    \                dp[j + x] = std::max(dp[j + x], dp[j] + y);\n        used +=\
    \ x;\n    }\n    long double extra = (cap - base) / 2, ans = 0;\n    for (std::size_t\
    \ j = 0; j <= s && j <= extra; ++j)\n        ans = std::max(ans, std::min(extra,\
    \ dp[j]));\n    return base + 2 * ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BisectedRectanglePerimeters.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BisectedRectanglePerimeters.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <cstddef>\n#include <cstdint>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\ninline std::optional<long double>\n\
    bisected_rectangle_perimeters(std::span<const std::pair<std::uint32_t, std::uint32_t>>\
    \ rect,\n                              long double cap) {\n    if (!std::isfinite(cap)\
    \ || cap < 0 || rect.size() > 100000)\n        throw std::invalid_argument(\"\
    finite nonnegative cap and <=100000 rectangles\");\n    std::size_t s = 0;\n \
    \   std::uint64_t base = 0;\n    for (auto [w, h] : rect) {\n        auto x =\
    \ std::min(w, h);\n        if (!x || x > 2000000 - s)\n            throw std::invalid_argument(\"\
    positive sides and short-side sum <=2e6\");\n        s += x;\n        base +=\
    \ 2 * (std::uint64_t(w) + h);\n    }\n    if (base > cap)\n        return std::nullopt;\n\
    \    std::vector<long double> dp(s + 1, -1);\n    dp[0] = 0;\n    std::size_t\
    \ used = 0;\n    for (auto [w, h] : rect) {\n        auto x = std::min(w, h);\n\
    \        auto y = std::hypot(static_cast<long double>(w), static_cast<long double>(h));\n\
    \        for (std::size_t j = used + 1; j-- > 0;)\n            if (dp[j] >= 0)\n\
    \                dp[j + x] = std::max(dp[j + x], dp[j] + y);\n        used +=\
    \ x;\n    }\n    long double extra = (cap - base) / 2, ans = 0;\n    for (std::size_t\
    \ j = 0; j <= s && j <= extra; ++j)\n        ans = std::max(ans, std::min(extra,\
    \ dp[j]));\n    return base + 2 * ans;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BisectedRectanglePerimeters.hpp
  requiredBy:
  - tests/multiset_expansion_18_samples.cpp
  - tests/multiset_expansion_18.cpp
  timestamp: '2026-12-27 17:38:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BisectedRectanglePerimeters.hpp
layout: document
title: "\u9577\u65B9\u5F62\u3092\u4E00\u679A\u4E00\u56DE\u307E\u3067\u7B49\u9762\u7A4D\
  \u306B\u4E8C\u5206\u3057\u3001\u4E0A\u9650\u4EE5\u4E0B\u306E\u6700\u5927\u5468\u9577\
  \u3092\u6C42\u3081\u308B"
---

正整数辺長の長方形から任意個を選び、それぞれ一本の直線で等面積に二分する。元の周長に切り口の両側を加えた全周長を考える。 指定上限を超えない最大値を返す。切断前から上限を超えるなら解なし。

## API

`bisected_rectangle_perimeters(rectangles,cap)`。辺は正整数、短辺合計200万以下、枚数10万以下、上限は有限非負。区間端の平方根には `long double` を用いる。

~~~cpp
#include "daily/algorithm/BisectedRectanglePerimeters.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint32_t>> a{ {3,4} }; assert(bisected_rectangle_perimeters(a,21)==21.L && !bisected_rectangle_perimeters(a,13));
}
~~~

## 正当性と計算量

長方形の中心を通る切り口を回転すると、その長さは短辺から対角線まで連続に変わる。ある部分集合の切り口合計も区間になる。短辺合計 $s$ ごとに到達できる最大の対角線合計だけを0-1 DPで保存すれば、共通左端 $s$ の区間を取り漏らさない。

短辺合計 $S$、枚数 $N$ に対し時間 $O(NS)$、空間 $O(S)$。
