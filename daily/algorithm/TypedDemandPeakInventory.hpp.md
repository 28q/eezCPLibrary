---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_08.cpp
    title: tests/sequence_transforms/range2_08.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TypedDemandPeakInventory.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TypedDemandPeakInventory.hpp
  bundledCode: "#line 2 \"daily/algorithm/TypedDemandPeakInventory.hpp\"\n       \
    \      // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TypedDemandPeakInventory.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TypedDemandPeakInventory.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <optional>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct TypedPeakPlan {\n  int peak;\n\
    \  std::vector<int> supplies;\n};\ninline std::optional<TypedPeakPlan>\ntyped_demand_peak_inventory(const\
    \ std::vector<std::pair<bool, int>> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  int n =\
    \ static_cast<int>(a.size());\n  std::map<int, int> need;\n  std::vector<bool>\
    \ take(n);\n  for (int i = n - 1; i >= 0; --i) {\n    auto [s, v] = a[i];\n  \
    \  if (!s) {\n      ++need[v];\n    } else {\n      auto it = need.find(v);\n\
    \      if (it != need.end()) {\n        take[i] = true;\n        if (--it->second\
    \ == 0) {\n          need.erase(it);\n        }\n      }\n    }\n  }\n  if (!need.empty())\
    \ {\n    return std::nullopt;\n  }\n  int have = 0;\n  TypedPeakPlan p{0, {}};\n\
    \  for (int i = 0; i < n; ++i) {\n    if (take[i]) {\n      p.supplies.push_back(i);\n\
    \      ++have;\n    } else if (!a[i].first) {\n      --have;\n    }\n    p.peak\
    \ = std::max(p.peak, have);\n  }\n  return p;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TypedDemandPeakInventory.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TypedDemandPeakInventory.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <optional>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct TypedPeakPlan {\n  int peak;\n\
    \  std::vector<int> supplies;\n};\ninline std::optional<TypedPeakPlan>\ntyped_demand_peak_inventory(const\
    \ std::vector<std::pair<bool, int>> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  int n =\
    \ static_cast<int>(a.size());\n  std::map<int, int> need;\n  std::vector<bool>\
    \ take(n);\n  for (int i = n - 1; i >= 0; --i) {\n    auto [s, v] = a[i];\n  \
    \  if (!s) {\n      ++need[v];\n    } else {\n      auto it = need.find(v);\n\
    \      if (it != need.end()) {\n        take[i] = true;\n        if (--it->second\
    \ == 0) {\n          need.erase(it);\n        }\n      }\n    }\n  }\n  if (!need.empty())\
    \ {\n    return std::nullopt;\n  }\n  int have = 0;\n  TypedPeakPlan p{0, {}};\n\
    \  for (int i = 0; i < n; ++i) {\n    if (take[i]) {\n      p.supplies.push_back(i);\n\
    \      ++have;\n    } else if (!a[i].first) {\n      --have;\n    }\n    p.peak\
    \ = std::max(p.peak, have);\n  }\n  return p;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TypedDemandPeakInventory.hpp
  requiredBy:
  - tests/sequence_transforms/range2_08.cpp
  timestamp: '2026-12-27 02:27:45+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TypedDemandPeakInventory.hpp
layout: document
title: "\u9700\u8981\u3092\u5168\u3066\u6E80\u305F\u3057\u4FDD\u7BA1\u6570\u306E\u30D4\
  \u30FC\u30AF\u3092\u6700\u5C0F\u306B\u3059\u308B\u63A1\u53D6\u8A08\u753B"
---

時刻順に品目付きの入手機会と必須消費が与えられる。各機会を受け取るか見送るか選び、全消費を満たしたときの同時保管個数のピークを最小化する。

## API

`eez::daily::typed_demand_peak_inventory(events)`

最少ピークと、受け取るイベントの 0 始まりの位置。実現不能なら `nullopt`。 ペア `(supply, type)` の true は任意入手、false は当該型の 1 個消費。初期在庫は空。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間 $O(N\log N)$、領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/TypedDemandPeakInventory.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=typed_demand_peak_inventory({ {true,3},{true,4},{true,3},{false,3} }); assert(p && p->peak==1 && p->supplies==std::vector<int>({2}));
}
~~~

## 成立する理由

消費を後ろから調べ、使える最も遅い同型の入手機会を割り当てる。既存の割当をより遅い未使用機会に付け替えても余分に保管する時間帯は増えない。後ろ向きの型別必要数でこの付け替えを一括実行できる。得た採用列を前から再生すればピークになる。

**関連問題：** [ABC333E](https://atcoder.jp/contests/abc333/tasks/abc333_e)
