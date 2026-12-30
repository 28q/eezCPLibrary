---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_18.cpp
    title: tests/sequence_transforms/range2_18.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LongestRunRemovalTrace.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LongestRunRemovalTrace.hpp
  bundledCode: "#line 2 \"daily/algorithm/LongestRunRemovalTrace.hpp\"\n         \
    \    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LongestRunRemovalTrace.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LongestRunRemovalTrace.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <set>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct LongestRunRemoval {\n  int first, value, count;\n};\ninline std::vector<LongestRunRemoval>\
    \ longest_run_removal_trace(const std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  std::vector<LongestRunRemoval>\
    \ g;\n  for (int i = 0; i < (int)a.size(); ++i) {\n    if (!g.empty() && g.back().value\
    \ == a[i]) {\n      ++g.back().count;\n    } else {\n      g.push_back({i, a[i],\
    \ 1});\n    }\n  }\n  int n = (int)g.size();\n  std::vector<int> prev(n), next(n);\n\
    \  std::set<std::pair<int, int>> ord;\n  for (int i = 0; i < n; ++i) {\n    prev[i]\
    \ = i - 1;\n    next[i] = i + 1;\n    ord.emplace(-g[i].count, i);\n  }\n  std::vector<LongestRunRemoval>\
    \ out;\n  while (!ord.empty()) {\n    int i = ord.begin()->second;\n    ord.erase(ord.begin());\n\
    \    out.push_back(g[i]);\n    int l = prev[i], r = next[i];\n    if (l >= 0)\
    \ {\n      next[l] = r;\n    }\n    if (r < n) {\n      prev[r] = l;\n    }\n\
    \    if (l >= 0 && r < n && g[l].value == g[r].value) {\n      ord.erase({-g[l].count,\
    \ l});\n      ord.erase({-g[r].count, r});\n      g[l].count += g[r].count;\n\
    \      next[l] = next[r];\n      if (next[r] < n) {\n        prev[next[r]] = l;\n\
    \      }\n      ord.emplace(-g[l].count, l);\n    }\n  }\n  return out;\n}\n}\
    \ // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LongestRunRemovalTrace.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LongestRunRemovalTrace.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <set>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct LongestRunRemoval {\n  int first, value, count;\n};\ninline std::vector<LongestRunRemoval>\
    \ longest_run_removal_trace(const std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  std::vector<LongestRunRemoval>\
    \ g;\n  for (int i = 0; i < (int)a.size(); ++i) {\n    if (!g.empty() && g.back().value\
    \ == a[i]) {\n      ++g.back().count;\n    } else {\n      g.push_back({i, a[i],\
    \ 1});\n    }\n  }\n  int n = (int)g.size();\n  std::vector<int> prev(n), next(n);\n\
    \  std::set<std::pair<int, int>> ord;\n  for (int i = 0; i < n; ++i) {\n    prev[i]\
    \ = i - 1;\n    next[i] = i + 1;\n    ord.emplace(-g[i].count, i);\n  }\n  std::vector<LongestRunRemoval>\
    \ out;\n  while (!ord.empty()) {\n    int i = ord.begin()->second;\n    ord.erase(ord.begin());\n\
    \    out.push_back(g[i]);\n    int l = prev[i], r = next[i];\n    if (l >= 0)\
    \ {\n      next[l] = r;\n    }\n    if (r < n) {\n      prev[r] = l;\n    }\n\
    \    if (l >= 0 && r < n && g[l].value == g[r].value) {\n      ord.erase({-g[l].count,\
    \ l});\n      ord.erase({-g[r].count, r});\n      g[l].count += g[r].count;\n\
    \      next[l] = next[r];\n      if (next[r] < n) {\n        prev[next[r]] = l;\n\
    \      }\n      ord.emplace(-g[l].count, l);\n    }\n  }\n  return out;\n}\n}\
    \ // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/LongestRunRemovalTrace.hpp
  requiredBy:
  - tests/sequence_transforms/range2_18.cpp
  timestamp: '2026-12-27 03:21:48+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LongestRunRemovalTrace.hpp
layout: document
title: "\u6700\u5927\u9577\u306E\u6975\u5927\u540C\u5024\u533A\u9593\u3092\u6700\u5DE6\
  \u512A\u5148\u3067\u53CD\u5FA9\u524A\u9664\u3059\u308B\u9806\u5E8F"
---

毎回、連続した同値要素が最も多い連を一つ消す。長さが並ぶなら最左を選び、左右を詰める。空になるまでの消去順を求める。

## API

`eez::daily::longest_run_removal_trace(a)`

各手の値・個数・元列での先頭添字。その手数は記録数に等しい。 つながった同値連は、元の列では途中が空いていても一つの連とみなす。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/LongestRunRemovalTrace.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=longest_run_removal_trace({2,5,5,2}); assert(p.size()==2 && p[0].value==5 && p[1].count==2 && p[1].first==0);
}
~~~

## 成立する理由

同値連を圧縮し、長さ降順・元位置昇順に管理する。消去で変わるのは左右隣が結合するかどうかだけなので、双方向の隣接と優先順位を局所的に直せばよい。

**関連問題：** [CF899E](https://codeforces.com/contest/899/problem/E)
