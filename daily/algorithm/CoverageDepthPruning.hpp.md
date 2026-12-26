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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CoverageDepthPruning.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CoverageDepthPruning.hpp
  bundledCode: "#line 2 \"daily/algorithm/CoverageDepthPruning.hpp\"\n           \
    \  // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CoverageDepthPruning.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CoverageDepthPruning.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <iterator>\n#include <limits>\n\
    #include <set>\n#include <stdexcept>\n#include <tuple>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\ninline std::vector<int> coverage_depth_pruning(const\
    \ std::vector<std::pair<int, int>> &a, int k) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (k <\
    \ 0) {\n    throw std::invalid_argument(\"negative capacity\");\n  }\n  using\
    \ E = std::pair<int, int>;\n  std::vector<std::tuple<int, int, int>> ord;\n  for\
    \ (int i = 0; i < (int)a.size(); ++i) {\n    auto [l, r] = a[i];\n    if (l >\
    \ r) {\n      throw std::invalid_argument(\"reversed interval\");\n    }\n   \
    \ ord.emplace_back(l, r, i);\n  }\n  std::sort(ord.begin(), ord.end());\n  std::set<E>\
    \ active;\n  std::vector<int> removed;\n  for (auto [l, r, i] : ord) {\n    while\
    \ (!active.empty() && active.begin()->first < l) {\n      active.erase(active.begin());\n\
    \    }\n    active.emplace(r, i);\n    if ((int)active.size() > k) {\n      auto\
    \ last = std::prev(active.end());\n      removed.push_back(last->second);\n  \
    \    active.erase(last);\n    }\n  }\n  std::sort(removed.begin(), removed.end());\n\
    \  return removed;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CoverageDepthPruning.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CoverageDepthPruning.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <iterator>\n#include <limits>\n\
    #include <set>\n#include <stdexcept>\n#include <tuple>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\ninline std::vector<int> coverage_depth_pruning(const\
    \ std::vector<std::pair<int, int>> &a, int k) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (k <\
    \ 0) {\n    throw std::invalid_argument(\"negative capacity\");\n  }\n  using\
    \ E = std::pair<int, int>;\n  std::vector<std::tuple<int, int, int>> ord;\n  for\
    \ (int i = 0; i < (int)a.size(); ++i) {\n    auto [l, r] = a[i];\n    if (l >\
    \ r) {\n      throw std::invalid_argument(\"reversed interval\");\n    }\n   \
    \ ord.emplace_back(l, r, i);\n  }\n  std::sort(ord.begin(), ord.end());\n  std::set<E>\
    \ active;\n  std::vector<int> removed;\n  for (auto [l, r, i] : ord) {\n    while\
    \ (!active.empty() && active.begin()->first < l) {\n      active.erase(active.begin());\n\
    \    }\n    active.emplace(r, i);\n    if ((int)active.size() > k) {\n      auto\
    \ last = std::prev(active.end());\n      removed.push_back(last->second);\n  \
    \    active.erase(last);\n    }\n  }\n  std::sort(removed.begin(), removed.end());\n\
    \  return removed;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CoverageDepthPruning.hpp
  requiredBy:
  - tests/sequence_transforms/range2_16.cpp
  timestamp: '2026-12-27 03:05:41+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CoverageDepthPruning.hpp
layout: document
title: "\u88AB\u8986\u91CD\u8907\u6570\u3092\u4E0A\u9650\u306B\u53CE\u3081\u308B\u6700\
  \u5C11\u533A\u9593\u524A\u9664"
---

閉区間の集合からなるべく少数を削り、どの位置の被覆本数も $K$ 以下にする。削除対象の元添字を求める。

## API

`eez::daily::coverage_depth_pruning(intervals,k)`

捨てる添字の昇順列。 上限は非負。端で接する区間も同時にその点を覆う。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/CoverageDepthPruning.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=coverage_depth_pruning({ {0,5},{1,2},{3,4} },1); assert(q==std::vector<int>{0});
}
~~~

## 成立する理由

左端順に追加して現在点を覆う本数が超過したら、右端が最も遅いものを一つ捨てる。別の区間を捨てる解をこれと交換すると、既に処理した点の上限を壊さず、未処理の点で残る被覆は増えない。

**関連問題：** [CF1249D2](https://codeforces.com/contest/1249/problem/D2)
