---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_12.cpp
    title: tests/sequence_transforms/range2_12.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SharedIntervalActivation.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SharedIntervalActivation.hpp
  bundledCode: "#line 2 \"daily/algorithm/SharedIntervalActivation.hpp\"\n       \
    \      // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SharedIntervalActivation.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SharedIntervalActivation.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <iterator>\n#include <limits>\n\
    #include <optional>\n#include <set>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct ActivationQuota {\n  int left, right, count;\n\
    };\ninline std::optional<std::vector<int>> shared_interval_activation(int n,\n\
    \                                                                  std::vector<ActivationQuota>\
    \ a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (n <\
    \ 0) {\n    throw std::invalid_argument(\"negative horizon\");\n  }\n  if (n >\
    \ std::numeric_limits<int>::max() / 2) {\n    throw std::length_error(\"horizon\
    \ too long\");\n  }\n  bool ok = true;\n  for (auto [l, r, q] : a) {\n    if (l\
    \ < 0 || l > r || r > n || q < 0) {\n      throw std::invalid_argument(\"invalid\
    \ quota\");\n    }\n    ok &= q <= r - l;\n  }\n  if (!ok) {\n    return std::nullopt;\n\
    \  }\n  std::sort(a.begin(), a.end(), [](auto x, auto y) { return x.right < y.right;\
    \ });\n  std::vector<int> bit(n + 1), chosen;\n  std::set<int> free;\n  for (int\
    \ i = 0; i < n; ++i) {\n    free.emplace_hint(free.end(), i);\n  }\n  auto pref\
    \ = [&](int r) {\n    int s = 0;\n    for (; r; r -= r & -r) {\n      s += bit[r];\n\
    \    }\n    return s;\n  };\n  for (auto [l, r, q] : a) {\n    int missing = q\
    \ - (pref(r) - pref(l));\n    while (missing-- > 0) {\n      auto it = std::prev(free.lower_bound(r));\n\
    \      int t = *it;\n      free.erase(it);\n      chosen.push_back(t);\n     \
    \ for (int j = t + 1; j <= n; j += j & -j) {\n        ++bit[j];\n      }\n   \
    \ }\n  }\n  std::sort(chosen.begin(), chosen.end());\n  return chosen;\n}\n} //\
    \ namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SharedIntervalActivation.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SharedIntervalActivation.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <iterator>\n#include <limits>\n\
    #include <optional>\n#include <set>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct ActivationQuota {\n  int left, right, count;\n\
    };\ninline std::optional<std::vector<int>> shared_interval_activation(int n,\n\
    \                                                                  std::vector<ActivationQuota>\
    \ a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (n <\
    \ 0) {\n    throw std::invalid_argument(\"negative horizon\");\n  }\n  if (n >\
    \ std::numeric_limits<int>::max() / 2) {\n    throw std::length_error(\"horizon\
    \ too long\");\n  }\n  bool ok = true;\n  for (auto [l, r, q] : a) {\n    if (l\
    \ < 0 || l > r || r > n || q < 0) {\n      throw std::invalid_argument(\"invalid\
    \ quota\");\n    }\n    ok &= q <= r - l;\n  }\n  if (!ok) {\n    return std::nullopt;\n\
    \  }\n  std::sort(a.begin(), a.end(), [](auto x, auto y) { return x.right < y.right;\
    \ });\n  std::vector<int> bit(n + 1), chosen;\n  std::set<int> free;\n  for (int\
    \ i = 0; i < n; ++i) {\n    free.emplace_hint(free.end(), i);\n  }\n  auto pref\
    \ = [&](int r) {\n    int s = 0;\n    for (; r; r -= r & -r) {\n      s += bit[r];\n\
    \    }\n    return s;\n  };\n  for (auto [l, r, q] : a) {\n    int missing = q\
    \ - (pref(r) - pref(l));\n    while (missing-- > 0) {\n      auto it = std::prev(free.lower_bound(r));\n\
    \      int t = *it;\n      free.erase(it);\n      chosen.push_back(t);\n     \
    \ for (int j = t + 1; j <= n; j += j & -j) {\n        ++bit[j];\n      }\n   \
    \ }\n  }\n  std::sort(chosen.begin(), chosen.end());\n  return chosen;\n}\n} //\
    \ namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SharedIntervalActivation.hpp
  requiredBy:
  - tests/sequence_transforms/range2_12.cpp
  timestamp: '2026-12-27 02:47:34+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SharedIntervalActivation.hpp
layout: document
title: "\u533A\u9593\u3054\u3068\u306E\u5FC5\u8981\u7A3C\u50CD\u65E5\u6570\u3092\u6E80\
  \u305F\u3059\u6700\u5C11\u306E\u8D77\u52D5\u65E5\u96C6\u5408"
---

$N$ 個の時刻と要求 $(l,r,k)$ が与えられる。すべての要求に対して $[l,r)$ に選ぶ時刻が $k$ 個以上になるよう、全体の選択数を最小化する。

## API

`eez::daily::shared_interval_activation(n,requirements)`

最少の起動時刻の昇順列。長さより大きな需要があれば `nullopt`。 各要素は `ActivationQuota{left,right,count}`。空区間と零需要を許す。負の需要・不正な区間は例外。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O((N+Q)\log(N+Q))$ 時間、$O(N+Q)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/SharedIntervalActivation.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=shared_interval_activation(6,{ {2,4,1},{4,6,1},{1,6,2} }); assert(p && p->size()==2);
}
~~~

## 成立する理由

終了が早い要求から処理し、足りない稼働時刻を区間右端から追加する。最適解の未確定の採用点を右側の候補へ交換しても、処理済み要求は確定点のみで成立し、後続要求の充足を損なわない。

**関連問題：** [LC2589](https://leetcode.com/problems/minimum-time-to-complete-all-tasks/)
