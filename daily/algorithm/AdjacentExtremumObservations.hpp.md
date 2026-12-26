---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_01.cpp
    title: tests/sequence_transforms/range2_01.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AdjacentExtremumObservations.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdjacentExtremumObservations.hpp
  bundledCode: "#line 2 \"daily/algorithm/AdjacentExtremumObservations.hpp\"\n   \
    \          // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdjacentExtremumObservations.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AdjacentExtremumObservations.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct AdjacentExtremumObservation {\n  int value;\n  bool maximum;\n};\n\
    // A true maximum flag means max(x[i],x[i+1]); false means min.\ninline std::optional<std::vector<int>>\n\
    adjacent_extremum_preimage(const std::vector<AdjacentExtremumObservation> &obs,\
    \ std::vector<int> lo,\n                           std::vector<int> hi) {\n  if\
    \ (lo.size() != hi.size() || obs.size() != (lo.empty() ? 0 : lo.size() - 1)) {\n\
    \    throw std::invalid_argument(\"extremum size mismatch\");\n  }\n  if (lo.size()\
    \ > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"too many observations\");\n  }\n  const int n = static_cast<int>(lo.size());\n\
    \  for (int i = 0; i + 1 < n; ++i) {\n    for (int j = i; j <= i + 1; ++j) {\n\
    \      if (obs[i].maximum) {\n        hi[j] = std::min(hi[j], obs[i].value);\n\
    \      } else {\n        lo[j] = std::max(lo[j], obs[i].value);\n      }\n   \
    \ }\n  }\n  for (int i = 0; i < n; ++i) {\n    if (lo[i] > hi[i]) {\n      return\
    \ std::nullopt;\n    }\n  }\n  if (n <= 1) {\n    return lo;\n  }\n  // d=0 attains\
    \ this observation at i; d=1 at i+1.\n  std::vector<std::array<int, 2>> parent(obs.size(),\
    \ {-1, -1});\n  for (int i = 0; i + 1 < n; ++i) {\n    for (int d = 0; d < 2;\
    \ ++d) {\n      const int v = obs[i].value;\n      if (lo[i + d] > v || hi[i +\
    \ d] < v) {\n        continue;\n      }\n      if (i == 0) {\n        parent[i][d]\
    \ = 2;\n        continue;\n      }\n      for (int prev = 0; prev < 2; ++prev)\
    \ {\n        if (parent[i - 1][prev] != -1 && !(prev == 1 && d == 0 && obs[i -\
    \ 1].value != v)) {\n          parent[i][d] = prev;\n          break;\n      \
    \  }\n      }\n    }\n  }\n  int d = parent.back()[0] != -1 ? 0 : 1;\n  if (parent.back()[d]\
    \ == -1) {\n    return std::nullopt;\n  }\n  for (int i = n - 2; i >= 0; --i)\
    \ {\n    lo[i + d] = obs[i].value;\n    d = parent[i][d];\n  }\n  return lo;\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdjacentExtremumObservations.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AdjacentExtremumObservations.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct AdjacentExtremumObservation {\n  int value;\n  bool maximum;\n};\n\
    // A true maximum flag means max(x[i],x[i+1]); false means min.\ninline std::optional<std::vector<int>>\n\
    adjacent_extremum_preimage(const std::vector<AdjacentExtremumObservation> &obs,\
    \ std::vector<int> lo,\n                           std::vector<int> hi) {\n  if\
    \ (lo.size() != hi.size() || obs.size() != (lo.empty() ? 0 : lo.size() - 1)) {\n\
    \    throw std::invalid_argument(\"extremum size mismatch\");\n  }\n  if (lo.size()\
    \ > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"too many observations\");\n  }\n  const int n = static_cast<int>(lo.size());\n\
    \  for (int i = 0; i + 1 < n; ++i) {\n    for (int j = i; j <= i + 1; ++j) {\n\
    \      if (obs[i].maximum) {\n        hi[j] = std::min(hi[j], obs[i].value);\n\
    \      } else {\n        lo[j] = std::max(lo[j], obs[i].value);\n      }\n   \
    \ }\n  }\n  for (int i = 0; i < n; ++i) {\n    if (lo[i] > hi[i]) {\n      return\
    \ std::nullopt;\n    }\n  }\n  if (n <= 1) {\n    return lo;\n  }\n  // d=0 attains\
    \ this observation at i; d=1 at i+1.\n  std::vector<std::array<int, 2>> parent(obs.size(),\
    \ {-1, -1});\n  for (int i = 0; i + 1 < n; ++i) {\n    for (int d = 0; d < 2;\
    \ ++d) {\n      const int v = obs[i].value;\n      if (lo[i + d] > v || hi[i +\
    \ d] < v) {\n        continue;\n      }\n      if (i == 0) {\n        parent[i][d]\
    \ = 2;\n        continue;\n      }\n      for (int prev = 0; prev < 2; ++prev)\
    \ {\n        if (parent[i - 1][prev] != -1 && !(prev == 1 && d == 0 && obs[i -\
    \ 1].value != v)) {\n          parent[i][d] = prev;\n          break;\n      \
    \  }\n      }\n    }\n  }\n  int d = parent.back()[0] != -1 ? 0 : 1;\n  if (parent.back()[d]\
    \ == -1) {\n    return std::nullopt;\n  }\n  for (int i = n - 2; i >= 0; --i)\
    \ {\n    lo[i + d] = obs[i].value;\n    d = parent[i][d];\n  }\n  return lo;\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/AdjacentExtremumObservations.hpp
  requiredBy:
  - tests/sequence_transforms/range2_01.cpp
  timestamp: '2026-12-27 02:00:25+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AdjacentExtremumObservations.hpp
layout: document
title: "\u96A3\u63A5\u5BFE\u306E\u6700\u5C0F\u5024\u30FB\u6700\u5927\u5024\u304C\u6DF7\
  \u5728\u3059\u308B\u89B3\u6E2C\u304B\u3089\u5217\u3092\u69CB\u6210\u3059\u308B"
---

各隣接対について、その最小値または最大値が一つ与えられる。点ごとの許容範囲内で観測をすべて満たす列を求める。

## API

`eez::daily::adjacent_extremum_preimage(obs,lo,hi)`

条件を満たす整数列。不能なら `nullopt`。 観測 `{value, maximum}` のフラグが `true` なら最大、`false` なら最小。閉区間 `[lo[i],hi[i]]`。長さ不正は `invalid_argument`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/AdjacentExtremumObservations.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto x=adjacent_extremum_preimage({ {2,false},{7,true} },{0,0,0},{9,9,9});
    assert(x && std::min((*x)[0],(*x)[1])==2 && std::max((*x)[1],(*x)[2])==7);
}
~~~

## 成立する理由

最小値の観測は両端の下限、最大値の観測は両端の上限を与える。それだけでなく、どちらか一端が観測値と等しくなければならない。辺ごとにその担当端点を選ぶ2状態DPを行う。連続する辺が同じ点を担当させるときだけ、指定値の一致を調べれば十分。未指定の点には下限を入れられる。
