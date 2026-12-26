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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OptimalRankedSubsequenceQueries.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OptimalRankedSubsequenceQueries.hpp
  bundledCode: "#line 2 \"daily/algorithm/OptimalRankedSubsequenceQueries.hpp\"\n\
    \             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OptimalRankedSubsequenceQueries.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OptimalRankedSubsequenceQueries.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <numeric>\n\
    #include <stdexcept>\n#include <tuple>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::vector<std::pair<int, int>>\noptimal_ranked_subsequence_queries(const\
    \ std::vector<int> &a,\n                                   const std::vector<std::pair<int,\
    \ int>> &qs) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (qs.size()\
    \ > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"too many queries\");\n  }\n  int n = (int)a.size();\n  std::vector<int>\
    \ ix(n);\n  std::iota(ix.begin(), ix.end(), 0);\n  std::sort(ix.begin(), ix.end(),\
    \ [&](int i, int j) { return a[i] != a[j] ? a[i] > a[j] : i < j; });\n  std::vector<std::tuple<int,\
    \ int, int>> queries;\n  for (int i = 0; i < (int)qs.size(); ++i) {\n    auto\
    \ [k, p] = qs[i];\n    if (k < 1 || k > n || p < 0 || p >= k) {\n      throw std::invalid_argument(\"\
    invalid rank query\");\n    }\n    queries.emplace_back(k, p, i);\n  }\n  std::sort(queries.begin(),\
    \ queries.end());\n  std::vector<int> fen(n + 1);\n  std::vector<std::pair<int,\
    \ int>> out(qs.size());\n  int have = 0, step = 1;\n  while (step <= n / 2) {\n\
    \    step *= 2;\n  }\n  for (auto [k, rank, id] : queries) {\n    while (have\
    \ < k) {\n      int pos = ix[have++];\n      for (int i = pos + 1; i <= n; i +=\
    \ i & -i) {\n        ++fen[i];\n      }\n    }\n    int point = 0;\n    for (int\
    \ d = step; d; d /= 2) {\n      if (point + d <= n && fen[point + d] <= rank)\
    \ {\n        rank -= fen[point + d];\n        point += d;\n      }\n    }\n  \
    \  out[id] = {point, a[point]};\n  }\n  return out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OptimalRankedSubsequenceQueries.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OptimalRankedSubsequenceQueries.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <numeric>\n\
    #include <stdexcept>\n#include <tuple>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::vector<std::pair<int, int>>\noptimal_ranked_subsequence_queries(const\
    \ std::vector<int> &a,\n                                   const std::vector<std::pair<int,\
    \ int>> &qs) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (qs.size()\
    \ > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"too many queries\");\n  }\n  int n = (int)a.size();\n  std::vector<int>\
    \ ix(n);\n  std::iota(ix.begin(), ix.end(), 0);\n  std::sort(ix.begin(), ix.end(),\
    \ [&](int i, int j) { return a[i] != a[j] ? a[i] > a[j] : i < j; });\n  std::vector<std::tuple<int,\
    \ int, int>> queries;\n  for (int i = 0; i < (int)qs.size(); ++i) {\n    auto\
    \ [k, p] = qs[i];\n    if (k < 1 || k > n || p < 0 || p >= k) {\n      throw std::invalid_argument(\"\
    invalid rank query\");\n    }\n    queries.emplace_back(k, p, i);\n  }\n  std::sort(queries.begin(),\
    \ queries.end());\n  std::vector<int> fen(n + 1);\n  std::vector<std::pair<int,\
    \ int>> out(qs.size());\n  int have = 0, step = 1;\n  while (step <= n / 2) {\n\
    \    step *= 2;\n  }\n  for (auto [k, rank, id] : queries) {\n    while (have\
    \ < k) {\n      int pos = ix[have++];\n      for (int i = pos + 1; i <= n; i +=\
    \ i & -i) {\n        ++fen[i];\n      }\n    }\n    int point = 0;\n    for (int\
    \ d = step; d; d /= 2) {\n      if (point + d <= n && fen[point + d] <= rank)\
    \ {\n        rank -= fen[point + d];\n        point += d;\n      }\n    }\n  \
    \  out[id] = {point, a[point]};\n  }\n  return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/OptimalRankedSubsequenceQueries.hpp
  requiredBy:
  - tests/sequence_transforms/range2_18.cpp
  timestamp: '2026-12-27 03:21:48+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OptimalRankedSubsequenceQueries.hpp
layout: document
title: "\u6700\u5927\u548C\u304B\u3064\u8F9E\u66F8\u9806\u6700\u5C0F\u306E\u90E8\u5206\
  \u5217\u306E\u6307\u5B9A\u8981\u7D20\u3092\u6C42\u3081\u308B"
---

整数列の長さ $K$ の部分列で和を最大にし、値列として辞書順が最小のものを採る。複数の $(K,P)$ に対し選ばれた列の位置 $P$ の元添字と値を返す。

## API

`eez::daily::optimal_ranked_subsequence_queries(a,queries)`

各問い合わせの (元添字,値)。同じ値の選択が複数なら先の出現を優先する。 $K$ は1以上、$P$ は0始まり。問い合わせは独立、回答順は入力順。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O((N+Q)\log(N+Q))$ 時間、$O(N+Q)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/OptimalRankedSubsequenceQueries.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=optimal_ranked_subsequence_queries({2,5,2,7},{ {3,0},{2,1} }); assert(q[0]==std::pair(0,2) && q[1]==std::pair(3,7));
}
~~~

## 成立する理由

最大和なら上位 $K$ 個の値を全て採る。足切りと同値な出現を早いものに交換すると、間にはそれ以上の値しかないので値列は辞書順で大きくならない。$K$ の昇順に位置を有効化し、元の位置順の第 $P$ 要素を数え上げ木で選ぶ。

**関連問題：** [CF1227D2](https://codeforces.com/contest/1227/problem/D2)
