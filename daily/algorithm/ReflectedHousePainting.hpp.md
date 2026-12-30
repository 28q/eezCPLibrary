---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_04.cpp
    title: tests/sequence_transforms/range2_04.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ReflectedHousePainting.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ReflectedHousePainting.hpp
  bundledCode: "#line 2 \"daily/algorithm/ReflectedHousePainting.hpp\"\n         \
    \    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ReflectedHousePainting.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ReflectedHousePainting.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::int64_t reflected_house_painting(const std::vector<std::array<int,\
    \ 3>> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (a.size()\
    \ % 2) {\n    throw std::invalid_argument(\"even sequence required\");\n  }\n\
    \  constexpr auto inf = std::numeric_limits<std::int64_t>::max();\n  using Table\
    \ = std::array<std::array<std::int64_t, 3>, 3>;\n  Table dp{};\n  for (std::size_t\
    \ i = 0; i < a.size() / 2; ++i) {\n    Table nd;\n    for (auto &row : nd) {\n\
    \      row.fill(inf);\n    }\n    for (int x = 0; x < 3; ++x) {\n      for (int\
    \ y = 0; y < 3; ++y) {\n        if (x != y) {\n          std::int64_t best = inf;\n\
    \          for (int u = 0; u < 3; ++u) {\n            for (int v = 0; v < 3; ++v)\
    \ {\n              if (u != x && v != y) {\n                best = std::min(best,\
    \ dp[u][v]);\n              }\n            }\n          }\n          if (best\
    \ != inf) {\n            nd[x][y] = best + a[i][x] + a[a.size() - 1 - i][y];\n\
    \          }\n        }\n      }\n    }\n    dp = nd;\n  }\n  std::int64_t best\
    \ = inf;\n  for (auto &row : dp) {\n    best = std::min(best, *std::min_element(row.begin(),\
    \ row.end()));\n  }\n  return best;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ReflectedHousePainting.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ReflectedHousePainting.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::int64_t reflected_house_painting(const std::vector<std::array<int,\
    \ 3>> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (a.size()\
    \ % 2) {\n    throw std::invalid_argument(\"even sequence required\");\n  }\n\
    \  constexpr auto inf = std::numeric_limits<std::int64_t>::max();\n  using Table\
    \ = std::array<std::array<std::int64_t, 3>, 3>;\n  Table dp{};\n  for (std::size_t\
    \ i = 0; i < a.size() / 2; ++i) {\n    Table nd;\n    for (auto &row : nd) {\n\
    \      row.fill(inf);\n    }\n    for (int x = 0; x < 3; ++x) {\n      for (int\
    \ y = 0; y < 3; ++y) {\n        if (x != y) {\n          std::int64_t best = inf;\n\
    \          for (int u = 0; u < 3; ++u) {\n            for (int v = 0; v < 3; ++v)\
    \ {\n              if (u != x && v != y) {\n                best = std::min(best,\
    \ dp[u][v]);\n              }\n            }\n          }\n          if (best\
    \ != inf) {\n            nd[x][y] = best + a[i][x] + a[a.size() - 1 - i][y];\n\
    \          }\n        }\n      }\n    }\n    dp = nd;\n  }\n  std::int64_t best\
    \ = inf;\n  for (auto &row : dp) {\n    best = std::min(best, *std::min_element(row.begin(),\
    \ row.end()));\n  }\n  return best;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ReflectedHousePainting.hpp
  requiredBy:
  - tests/sequence_transforms/range2_04.cpp
  timestamp: '2026-12-27 02:11:50+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ReflectedHousePainting.hpp
layout: document
title: "\u96A3\u63A5\u4F4D\u7F6E\u3068\u5DE6\u53F3\u5BFE\u79F0\u4F4D\u7F6E\u304C\u7570\
  \u8272\u306B\u306A\u308B3\u5F69\u8272\u306E\u6700\u5C0F\u8CBB\u7528"
---

偶数長の列の各位置に3色の費用が与えられる。隣接位置および左右対称位置の両端を異色にする最小彩色費用を求める。

## API

`eez::daily::reflected_house_painting(cost)`

最小塗装費用。費用は負でもよい。 偶数長のみ。奇数長は `invalid_argument`。空列は 0。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 固定 3 色で時間 $O(N)$、補助領域 $O(1)$。

## 使用例

~~~cpp
#include "daily/algorithm/ReflectedHousePainting.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::array<int,3>> c(4,{1,5,9}); assert(reflected_house_painting(c)==12);
}
~~~

## 成立する理由

外から内に家を二軒ずつ塗る。決定済みの家に対する新しい制約は、左右それぞれの直前の色だけなので、その 2 色を状態にして全候補を比較する。異なる 2 色を列挙すれば中央の隣接制約も満たす。

**関連問題：** [LC3429](https://leetcode.com/problems/paint-house-iv/)
