---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_17.cpp
    title: tests/sequence_transforms/range2_17.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MaximumMinimumMexPartition.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MaximumMinimumMexPartition.hpp
  bundledCode: "#line 2 \"daily/algorithm/MaximumMinimumMexPartition.hpp\"\n     \
    \        // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MaximumMinimumMexPartition.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MaximumMinimumMexPartition.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <optional>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct MinimumMexPlan\
    \ {\n  int mex;\n  std::vector<int> ends;\n};\ninline std::optional<MinimumMexPlan>\
    \ maximum_minimum_mex_partition(const std::vector<int> &a,\n                 \
    \                                                  int k) {\n  if (a.size() >\
    \ static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"sequence too long\");\n  }\n  if (k <= 0) {\n    throw std::invalid_argument(\"\
    nonpositive segment count\");\n  }\n  int n = (int)a.size();\n  if (k > n) {\n\
    \    return std::nullopt;\n  }\n  auto blocks = [&](int x, std::vector<int> *record)\
    \ {\n    std::vector<int> seen(x, -1);\n    int s = 0, distinct = 0;\n    for\
    \ (int i = 0; i < n; ++i) {\n      int v = a[i];\n      if (v >= 0 && v < x &&\
    \ seen[v] != s) {\n        seen[v] = s;\n        ++distinct;\n      }\n      if\
    \ (distinct == x) {\n        if (record && s < k - 1) {\n          record->push_back(i\
    \ + 1);\n        }\n        ++s;\n        distinct = 0;\n        if (s == k) {\n\
    \          break;\n        }\n      }\n    }\n    return s;\n  };\n  int l = 0,\
    \ r = n / k + 1;\n  while (r - l > 1) {\n    int mid = l + (r - l) / 2;\n    if\
    \ (blocks(mid, nullptr) >= k) {\n      l = mid;\n    } else {\n      r = mid;\n\
    \    }\n  }\n  MinimumMexPlan ans{l, {}};\n  blocks(l, &ans.ends);\n  ans.ends.push_back(n);\n\
    \  return ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MaximumMinimumMexPartition.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MaximumMinimumMexPartition.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <optional>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct MinimumMexPlan\
    \ {\n  int mex;\n  std::vector<int> ends;\n};\ninline std::optional<MinimumMexPlan>\
    \ maximum_minimum_mex_partition(const std::vector<int> &a,\n                 \
    \                                                  int k) {\n  if (a.size() >\
    \ static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"sequence too long\");\n  }\n  if (k <= 0) {\n    throw std::invalid_argument(\"\
    nonpositive segment count\");\n  }\n  int n = (int)a.size();\n  if (k > n) {\n\
    \    return std::nullopt;\n  }\n  auto blocks = [&](int x, std::vector<int> *record)\
    \ {\n    std::vector<int> seen(x, -1);\n    int s = 0, distinct = 0;\n    for\
    \ (int i = 0; i < n; ++i) {\n      int v = a[i];\n      if (v >= 0 && v < x &&\
    \ seen[v] != s) {\n        seen[v] = s;\n        ++distinct;\n      }\n      if\
    \ (distinct == x) {\n        if (record && s < k - 1) {\n          record->push_back(i\
    \ + 1);\n        }\n        ++s;\n        distinct = 0;\n        if (s == k) {\n\
    \          break;\n        }\n      }\n    }\n    return s;\n  };\n  int l = 0,\
    \ r = n / k + 1;\n  while (r - l > 1) {\n    int mid = l + (r - l) / 2;\n    if\
    \ (blocks(mid, nullptr) >= k) {\n      l = mid;\n    } else {\n      r = mid;\n\
    \    }\n  }\n  MinimumMexPlan ans{l, {}};\n  blocks(l, &ans.ends);\n  ans.ends.push_back(n);\n\
    \  return ans;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MaximumMinimumMexPartition.hpp
  requiredBy:
  - tests/sequence_transforms/range2_17.cpp
  timestamp: '2026-12-27 03:21:48+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MaximumMinimumMexPartition.hpp
layout: document
title: "\u5168\u30D6\u30ED\u30C3\u30AF\u306E MEX \u306E\u6700\u5C0F\u5024\u3092\u6700\
  \u5927\u306B\u3059\u308B\u5206\u5272"
---

整数列を指定数 $K$ 個の非空な連続区間に分ける。どの区間にも現れない最小の非負整数を区間の MEX として、その最小値を最大化する。

## API

`eez::daily::maximum_minimum_mex_partition(a,k)`

最適な最小 MEX と各区間の半開右端。分割不能なら nullopt。 負値と重複は許す。$K$ は正。元要素より多くの区間には分けられない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log(N/K+2))$ 時間、$O(N/K+K)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/MaximumMinimumMexPartition.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=maximum_minimum_mex_partition({0,1,2,0,1},2); assert(p && p->mex==2 && p->ends.back()==5);
}
~~~

## 成立する理由

MEX が少なくとも $x$ である条件は $0$ から $x-1$ がすべてあること。早く満たした時点で切ると将来に最も多く要素が残り、作れる区間数が最大になる。余った末尾は最終区間に合わせてよい。

**関連問題：** [CF2093E](https://codeforces.com/contest/2093/problem/E)
