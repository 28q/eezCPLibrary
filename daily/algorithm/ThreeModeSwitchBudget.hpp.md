---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_05.cpp
    title: tests/sequence_transforms/range2_05.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeModeSwitchBudget.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeModeSwitchBudget.hpp
  bundledCode: "#line 2 \"daily/algorithm/ThreeModeSwitchBudget.hpp\"\n          \
    \   // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeModeSwitchBudget.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeModeSwitchBudget.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::int64_t three_mode_switch_budget(const std::vector<std::array<int,\
    \ 3>> &a, int budget) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (budget\
    \ < 0) {\n    throw std::invalid_argument(\"negative switch budget\");\n  }\n\
    \  if (a.empty()) {\n    return 0;\n  }\n  int k = std::min(budget, static_cast<int>(a.size())\
    \ - 1);\n  using T = std::array<std::int64_t, 3>;\n  std::vector<T> d(k + 1),\
    \ old;\n  for (auto &r : d) {\n    for (int s = 0; s < 3; ++s) {\n      r[s] =\
    \ a[0][s];\n    }\n  }\n  for (std::size_t i = 1; i < a.size(); ++i) {\n    old\
    \ = d;\n    for (int j = 0; j <= k; ++j) {\n      for (int s = 0; s < 3; ++s)\
    \ {\n        auto v = old[j][s];\n        if (j) {\n          v = std::max({v,\
    \ old[j - 1][(s + 1) % 3], old[j - 1][(s + 2) % 3]});\n        }\n        d[j][s]\
    \ = v + a[i][s];\n      }\n    }\n  }\n  return *std::max_element(d[k].begin(),\
    \ d[k].end());\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeModeSwitchBudget.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeModeSwitchBudget.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::int64_t three_mode_switch_budget(const std::vector<std::array<int,\
    \ 3>> &a, int budget) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (budget\
    \ < 0) {\n    throw std::invalid_argument(\"negative switch budget\");\n  }\n\
    \  if (a.empty()) {\n    return 0;\n  }\n  int k = std::min(budget, static_cast<int>(a.size())\
    \ - 1);\n  using T = std::array<std::int64_t, 3>;\n  std::vector<T> d(k + 1),\
    \ old;\n  for (auto &r : d) {\n    for (int s = 0; s < 3; ++s) {\n      r[s] =\
    \ a[0][s];\n    }\n  }\n  for (std::size_t i = 1; i < a.size(); ++i) {\n    old\
    \ = d;\n    for (int j = 0; j <= k; ++j) {\n      for (int s = 0; s < 3; ++s)\
    \ {\n        auto v = old[j][s];\n        if (j) {\n          v = std::max({v,\
    \ old[j - 1][(s + 1) % 3], old[j - 1][(s + 2) % 3]});\n        }\n        d[j][s]\
    \ = v + a[i][s];\n      }\n    }\n  }\n  return *std::max_element(d[k].begin(),\
    \ d[k].end());\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ThreeModeSwitchBudget.hpp
  requiredBy:
  - tests/sequence_transforms/range2_05.cpp
  timestamp: '2026-12-27 02:11:50+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ThreeModeSwitchBudget.hpp
layout: document
title: "3\u72B6\u614B\u306E\u5909\u66F4\u56DE\u6570\u5236\u7D04\u4ED8\u304D\u6642\u523B\
  \u5225\u91CD\u307F\u548C\u306E\u6700\u5927\u5316"
---

各時刻で3状態のいずれかを選び、その重みを得る。隣接時刻で異なる状態への変更は K 回以内（初期状態は自由）として重み和を最大化する。

## API

`eez::daily::three_mode_switch_budget(rewards, budget)`

最大総得点。負の得点でも毎時刻一つを選ぶ。 予算は非負。負は `invalid_argument`。空列の総得点は 0。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間 $O(N(1+\min(N,K)))$、領域 $O(1+\min(N,K))$。

## 使用例

~~~cpp
#include "daily/algorithm/ThreeModeSwitchBudget.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::array<int,3>> p={ {5,0,0},{0,5,0},{0,0,5} }; assert(three_mode_switch_budget(p,1)==10);
}
~~~

## 成立する理由

現在のモードと残り変更回数だけで次の選択の可否が決まる。現在のモード維持と他の二モードからの変更を比較し当日の得点を加える。時刻の一つ前の層だけ保持すればよい。

**関連問題：** [USACO 2017 January Gold Hoof Paper Scissors](https://usaco.org/index.php?page=viewproblem2&cpid=694)
