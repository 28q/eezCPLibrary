---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_06.cpp
    title: tests/sequence_transforms/range2_06.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/GreaterCountStreamSplit.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GreaterCountStreamSplit.hpp
  bundledCode: "#line 2 \"daily/algorithm/GreaterCountStreamSplit.hpp\"\n        \
    \     // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GreaterCountStreamSplit.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/GreaterCountStreamSplit.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::array<std::vector<int>, 2> greater_count_stream_split(const std::vector<int>\
    \ &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  auto coord\
    \ = a;\n  std::sort(coord.begin(), coord.end());\n  coord.erase(std::unique(coord.begin(),\
    \ coord.end()), coord.end());\n  std::vector<int> tree(coord.size() + 1);\n  std::array<std::vector<int>,\
    \ 2> out;\n  for (int i = 0; i < static_cast<int>(a.size()); ++i) {\n    int j\
    \ = 1 +\n            static_cast<int>(std::lower_bound(coord.begin(), coord.end(),\
    \ a[i]) - coord.begin()),\n        sm = 0;\n    for (int t = j; t; t -= t & -t)\
    \ {\n      sm += tree[t];\n    }\n    int bal = static_cast<int>(out[0].size())\
    \ - static_cast<int>(out[1].size()), delta = bal - sm;\n    int side = i < 2 ?\
    \ i : ((delta < 0 || (delta == 0 && bal > 0)) ? 1 : 0);\n    out[side].push_back(i);\n\
    \    for (int t = j; t < static_cast<int>(tree.size()); t += t & -t) {\n     \
    \ tree[t] += side ? -1 : 1;\n    }\n  }\n  return out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GreaterCountStreamSplit.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/GreaterCountStreamSplit.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::array<std::vector<int>, 2> greater_count_stream_split(const std::vector<int>\
    \ &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  auto coord\
    \ = a;\n  std::sort(coord.begin(), coord.end());\n  coord.erase(std::unique(coord.begin(),\
    \ coord.end()), coord.end());\n  std::vector<int> tree(coord.size() + 1);\n  std::array<std::vector<int>,\
    \ 2> out;\n  for (int i = 0; i < static_cast<int>(a.size()); ++i) {\n    int j\
    \ = 1 +\n            static_cast<int>(std::lower_bound(coord.begin(), coord.end(),\
    \ a[i]) - coord.begin()),\n        sm = 0;\n    for (int t = j; t; t -= t & -t)\
    \ {\n      sm += tree[t];\n    }\n    int bal = static_cast<int>(out[0].size())\
    \ - static_cast<int>(out[1].size()), delta = bal - sm;\n    int side = i < 2 ?\
    \ i : ((delta < 0 || (delta == 0 && bal > 0)) ? 1 : 0);\n    out[side].push_back(i);\n\
    \    for (int t = j; t < static_cast<int>(tree.size()); t += t & -t) {\n     \
    \ tree[t] += side ? -1 : 1;\n    }\n  }\n  return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/GreaterCountStreamSplit.hpp
  requiredBy:
  - tests/sequence_transforms/range2_06.cpp
  timestamp: '2026-12-27 02:11:50+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/GreaterCountStreamSplit.hpp
layout: document
title: "\u5148\u884C\u3059\u308B\u5927\u304D\u306A\u5024\u306E\u500B\u6570\u3067\u4E8C\
  \u5217\u306B\u632F\u308A\u5206\u3051\u308B"
---

最初の二値を別々の列に置く。以降は新しい値より大きい値の個数が多い列に追加し、同数なら列長が短い方、長さも同じなら第一列を選ぶ。

## API

`eez::daily::greater_count_stream_split(a)`

二列それぞれに入った元の添字を順序通りに返す。 空列と一要素もそのまま扱える。等しい値は「大きい」に数えない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間 $O(N\log N)$、領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/GreaterCountStreamSplit.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=greater_count_stream_split({2,1,3,3}); assert(p[0]==std::vector<int>({0,2}));
}
~~~

## 成立する理由

各値までの二列の出現数の差だけを Fenwick 木に持つ。列長の差から、その値以下の数の差を引くと、その値より大きい数の差になる。正負とタイブレークで選ぶと定義通りに振り分けられる。

**関連問題：** [LC3072](https://leetcode.com/problems/distribute-elements-into-two-arrays-ii/)
