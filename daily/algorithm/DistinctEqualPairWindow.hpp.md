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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctEqualPairWindow.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistinctEqualPairWindow.hpp
  bundledCode: "#line 2 \"daily/algorithm/DistinctEqualPairWindow.hpp\"\n        \
    \     // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistinctEqualPairWindow.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctEqualPairWindow.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\n\
    namespace eez::daily {\ninline std::pair<int, int> distinct_equal_pair_window(const\
    \ std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  std::pair<int,\
    \ int> best{0, 0};\n  int n = static_cast<int>(a.size());\n  for (int s = 0; s\
    \ < 2; ++s) {\n    std::map<int, int> last;\n    int l = s;\n    for (int i =\
    \ s; i + 1 < n; i += 2) {\n      if (a[i] != a[i + 1]) {\n        l = i + 2;\n\
    \        continue;\n      }\n      auto it = last.find(a[i]);\n      if (it !=\
    \ last.end()) {\n        l = std::max(l, it->second + 2);\n      }\n      last[a[i]]\
    \ = i;\n      int len = i + 2 - l, old = best.second - best.first;\n      if (len\
    \ > old || (len == old && l < best.first)) {\n        best = {l, i + 2};\n   \
    \   }\n    }\n  }\n  return best;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistinctEqualPairWindow.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctEqualPairWindow.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\n\
    namespace eez::daily {\ninline std::pair<int, int> distinct_equal_pair_window(const\
    \ std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  std::pair<int,\
    \ int> best{0, 0};\n  int n = static_cast<int>(a.size());\n  for (int s = 0; s\
    \ < 2; ++s) {\n    std::map<int, int> last;\n    int l = s;\n    for (int i =\
    \ s; i + 1 < n; i += 2) {\n      if (a[i] != a[i + 1]) {\n        l = i + 2;\n\
    \        continue;\n      }\n      auto it = last.find(a[i]);\n      if (it !=\
    \ last.end()) {\n        l = std::max(l, it->second + 2);\n      }\n      last[a[i]]\
    \ = i;\n      int len = i + 2 - l, old = best.second - best.first;\n      if (len\
    \ > old || (len == old && l < best.first)) {\n        best = {l, i + 2};\n   \
    \   }\n    }\n  }\n  return best;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DistinctEqualPairWindow.hpp
  requiredBy:
  - tests/sequence_transforms/range2_08.cpp
  timestamp: '2026-12-27 02:27:45+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DistinctEqualPairWindow.hpp
layout: document
title: "\u5404\u5024\u304C\u7B49\u3057\u3044\u4E8C\u500B\u7D44\u3060\u3051\u306B\u4E00\
  \u56DE\u305A\u3064\u73FE\u308C\u308B\u6700\u9577\u533A\u9593\u3092\u6B8B\u3059"
---

両端を好きな個数ずつ削り、残る列を「同じ値 2 個ずつの組からなり、各値の組は一度だけ」の形にする。残せる最長区間を求める。

## API

`eez::daily::distinct_equal_pair_window(a)`

0 始まり半開区間。最長が複数なら最も左のもの、有効な非空区間がないなら `[0,0)`。 任意の int の列を受け付ける。偶数開始・奇数開始の両方が対象。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間 $O(N\log N)$、領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/DistinctEqualPairWindow.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto w=distinct_equal_pair_window({9,1,1,2,2,1,1}); assert(w.first==1 && w.second==5);
}
~~~

## 成立する理由

区間左端の偶奇を固定すると、元列をずらさず二個ずつ読むことができる。二個が異なる組なら窓をリセットし、同じなら直前の同値組を除くまで左端を進める。各右端で合法な最長窓が得られる。

**関連問題：** [ABC381D](https://atcoder.jp/contests/abc381/tasks/abc381_d)
