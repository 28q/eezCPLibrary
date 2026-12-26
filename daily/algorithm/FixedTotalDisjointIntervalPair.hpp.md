---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_24.cpp
    title: tests/sequence_transforms/range2_24.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FixedTotalDisjointIntervalPair.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FixedTotalDisjointIntervalPair.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/FixedTotalDisjointIntervalPair.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FixedTotalDisjointIntervalPair.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FixedTotalDisjointIntervalPair.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <map>\n#include <numeric>\n#include <optional>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    struct LengthPricedInterval {\n  int l, r, cost;\n};\nstruct TotalLengthPair {\n\
    \  std::int64_t cost;\n  int first, second;\n};\ninline std::optional<TotalLengthPair>\n\
    fixed_total_disjoint_interval_pair(const std::vector<LengthPricedInterval> &a,\n\
    \                                   std::int64_t length) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  using I\
    \ = std::int64_t;\n  int n = (int)a.size();\n  std::vector<int> order(n), ends(n);\n\
    \  for (auto s : a) {\n    if (s.l >= s.r) {\n      throw std::invalid_argument(\"\
    nonpositive length\");\n    }\n  }\n  if (length <= 0) {\n    return std::nullopt;\n\
    \  }\n  std::iota(order.begin(), order.end(), 0);\n  ends = order;\n  std::sort(order.begin(),\
    \ order.end(), [&](int x, int y) { return a[x].l < a[y].l; });\n  std::sort(ends.begin(),\
    \ ends.end(), [&](int x, int y) { return a[x].r < a[y].r; });\n  auto dur = [&](int\
    \ i) { return static_cast<I>(a[i].r) - a[i].l; };\n  std::map<I, std::pair<int,\
    \ int>> best;\n  int j = 0;\n  std::optional<TotalLengthPair> sol;\n  for (int\
    \ i : order) {\n    while (j < n && a[ends[j]].r <= a[i].l) {\n      int z = ends[j++];\n\
    \      auto [it, fresh] = best.try_emplace(dur(z), a[z].cost, z);\n      if (!fresh\
    \ && a[z].cost < it->second.first) {\n        it->second = {a[z].cost, z};\n \
    \     }\n    }\n    auto it = best.find(length - dur(i));\n    if (it != best.end())\
    \ {\n      I x = static_cast<I>(it->second.first) + a[i].cost;\n      if (!sol\
    \ || x < sol->cost) {\n        sol = TotalLengthPair{x, it->second.second, i};\n\
    \      }\n    }\n  }\n  return sol;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/FixedTotalDisjointIntervalPair.hpp
  requiredBy:
  - tests/sequence_transforms/range2_24.cpp
  timestamp: '2026-12-27 03:34:13+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FixedTotalDisjointIntervalPair.hpp
layout: document
title: "\u5408\u8A08\u9577\u304C\u6307\u5B9A\u5024\u306E\u975E\u4EA4\u5DEE\u533A\u9593\
  \u4E8C\u672C\u3092\u6700\u5B89\u3067\u9078\u3076"
---

開始・終了・費用のある複数の区間から、重ならず長さの和が指定値となるちょうど二本を選び、総費用を最小化する。

## API

`eez::daily::fixed_total_disjoint_interval_pair(offers,length)`

最少総費用と、左・右に採用した元の区間番号。存在しなければ nullopt。 区間は非空半開で、接点共有は可。端点・費用は int、合計長は int64_t。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/FixedTotalDisjointIntervalPair.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=fixed_total_disjoint_interval_pair({ {0,2,3},{2,5,4},{4,7,8} },5); assert(p && p->cost==7);
}
~~~

## 成立する理由

右区間を開始位置順に走査する。既に終了した全区間を長さ別の最安費用に追加すれば、現在の長さに足りない長さだけを引いて最良ペアがわかる。

**関連問題：** [CF822C](https://codeforces.com/contest/822/problem/C)
