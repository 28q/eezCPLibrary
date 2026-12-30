---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_16.cpp
    title: tests/sequence_transforms/range2_16.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AntennaRadiusCover.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AntennaRadiusCover.hpp
  bundledCode: "#line 2 \"daily/algorithm/AntennaRadiusCover.hpp\"\n             //\
    \ https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AntennaRadiusCover.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AntennaRadiusCover.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct AntennaCoverPlan {\n  int cost;\n  std::vector<int>\
    \ radius;\n};\ninline std::optional<AntennaCoverPlan>\nantenna_radius_cover(int\
    \ m, const std::vector<std::pair<int, int>> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (m <\
    \ 0) {\n    throw std::invalid_argument(\"negative horizon\");\n  }\n  if (m >\
    \ std::numeric_limits<int>::max() / 2) {\n    throw std::length_error(\"horizon\
    \ too long\");\n  }\n  std::vector<int> rad;\n  for (auto [x, s] : a) {\n    if\
    \ (x < 0 || x >= m || s < 0) {\n      throw std::invalid_argument(\"invalid antenna\"\
    );\n    }\n    rad.push_back(s);\n  }\n  if (!m) {\n    return AntennaCoverPlan{0,\
    \ {}};\n  }\n  if (a.empty()) {\n    return std::nullopt;\n  }\n  constexpr int\
    \ inf = std::numeric_limits<int>::max();\n  std::vector<int> d(m + 1, inf), prev(m\
    \ + 1), which(m + 1), size(m + 1);\n  d[0] = 0;\n  for (int i = 0; i < m; ++i)\
    \ {\n    if (d[i] == inf) {\n      continue;\n    }\n    auto put = [&](int end,\
    \ int cost, int id, int z) {\n      if (cost < d[end]) {\n        d[end] = cost;\n\
    \        prev[end] = i;\n        which[end] = id;\n        size[end] = z;\n  \
    \    }\n    };\n    if (i) {\n      put(i + 1, d[i] + 1, -1, 0);\n    }\n    for\
    \ (int j = 0; j < (int)a.size(); ++j) {\n      auto [x, r] = a[j];\n      int\
    \ z = std::max(r, x > i ? x - i : i - x),\n          end = (int)std::min<std::int64_t>(m,\
    \ std::int64_t(x) + z + 1);\n      put(end, d[i] + (z - r), j, z);\n    }\n  }\n\
    \  std::vector<int> path;\n  for (int x = m; x; x = prev[x]) {\n    path.push_back(x);\n\
    \  }\n  int last = -1;\n  for (auto it = path.rbegin(); it != path.rend(); ++it)\
    \ {\n    int end = *it;\n    if (which[end] >= 0) {\n      last = which[end];\n\
    \      rad[last] = std::max(rad[last], size[end]);\n    } else {\n      rad[last]\
    \ = std::max(rad[last], end - 1 - a[last].first);\n    }\n  }\n  return AntennaCoverPlan{d[m],\
    \ rad};\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AntennaRadiusCover.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AntennaRadiusCover.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct AntennaCoverPlan {\n  int cost;\n  std::vector<int>\
    \ radius;\n};\ninline std::optional<AntennaCoverPlan>\nantenna_radius_cover(int\
    \ m, const std::vector<std::pair<int, int>> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (m <\
    \ 0) {\n    throw std::invalid_argument(\"negative horizon\");\n  }\n  if (m >\
    \ std::numeric_limits<int>::max() / 2) {\n    throw std::length_error(\"horizon\
    \ too long\");\n  }\n  std::vector<int> rad;\n  for (auto [x, s] : a) {\n    if\
    \ (x < 0 || x >= m || s < 0) {\n      throw std::invalid_argument(\"invalid antenna\"\
    );\n    }\n    rad.push_back(s);\n  }\n  if (!m) {\n    return AntennaCoverPlan{0,\
    \ {}};\n  }\n  if (a.empty()) {\n    return std::nullopt;\n  }\n  constexpr int\
    \ inf = std::numeric_limits<int>::max();\n  std::vector<int> d(m + 1, inf), prev(m\
    \ + 1), which(m + 1), size(m + 1);\n  d[0] = 0;\n  for (int i = 0; i < m; ++i)\
    \ {\n    if (d[i] == inf) {\n      continue;\n    }\n    auto put = [&](int end,\
    \ int cost, int id, int z) {\n      if (cost < d[end]) {\n        d[end] = cost;\n\
    \        prev[end] = i;\n        which[end] = id;\n        size[end] = z;\n  \
    \    }\n    };\n    if (i) {\n      put(i + 1, d[i] + 1, -1, 0);\n    }\n    for\
    \ (int j = 0; j < (int)a.size(); ++j) {\n      auto [x, r] = a[j];\n      int\
    \ z = std::max(r, x > i ? x - i : i - x),\n          end = (int)std::min<std::int64_t>(m,\
    \ std::int64_t(x) + z + 1);\n      put(end, d[i] + (z - r), j, z);\n    }\n  }\n\
    \  std::vector<int> path;\n  for (int x = m; x; x = prev[x]) {\n    path.push_back(x);\n\
    \  }\n  int last = -1;\n  for (auto it = path.rbegin(); it != path.rend(); ++it)\
    \ {\n    int end = *it;\n    if (which[end] >= 0) {\n      last = which[end];\n\
    \      rad[last] = std::max(rad[last], size[end]);\n    } else {\n      rad[last]\
    \ = std::max(rad[last], end - 1 - a[last].first);\n    }\n  }\n  return AntennaCoverPlan{d[m],\
    \ rad};\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/AntennaRadiusCover.hpp
  requiredBy:
  - tests/sequence_transforms/range2_16.cpp
  timestamp: '2026-12-27 03:05:41+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AntennaRadiusCover.hpp
layout: document
title: "\u534A\u5F84\u3092\u5897\u3084\u3057\u3066\u6574\u6570\u70B9\u5217\u3092\u8986\
  \u3046\u6700\u5C0F\u8CBB\u7528\u3092\u5FA9\u5143\u3059\u308B"
---

整数座標と初期半径の組が与えられる。各半径を1増やす費用を1とし、対応する閉区間の和集合が指定された範囲の全整数点を含むようにする。最小総費用と最終半径を求める。

## API

`eez::daily::antenna_radius_cover(m,antennas)`

最小増加合計と入力順の最終半径。正の長さの列にアンテナが無ければ nullopt。 中心は列内、半径は非負。列外まで届いてよい。空列はアンテナなしで費用零。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(M(N+1))$ 時間、$O(M+N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/AntennaRadiusCover.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=antenna_radius_cover(5,{ {2,0} }); assert(p && p->cost==2 && p->radius[0]==2);
}
~~~

## 成立する理由

先頭 $i$ 点を覆った状態から、次の点まで届く最小半径にしたアンテナを加える。もっと広げる場合は、直前の右端アンテナを費用一で一マス延ばす遷移を重ねればよい。逆に各遷移は実行でき、同じアンテナを再利用する場合は最大半径だけが必要である。

**関連問題：** [CF1253E](https://codeforces.com/contest/1253/problem/E)
