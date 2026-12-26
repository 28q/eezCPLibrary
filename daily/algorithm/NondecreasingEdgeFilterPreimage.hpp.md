---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_03.cpp
    title: tests/sequence_transforms/range2_03.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/NondecreasingEdgeFilterPreimage.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NondecreasingEdgeFilterPreimage.hpp
  bundledCode: "#line 2 \"daily/algorithm/NondecreasingEdgeFilterPreimage.hpp\"\n\
    \             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NondecreasingEdgeFilterPreimage.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/NondecreasingEdgeFilterPreimage.hpp.html\n\
    #include <cstddef>\n#include <limits>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\n// Filter emits first entry and each later entry at\
    \ least as large as its immediate predecessor.\ninline std::vector<int> nondecreasing_edge_filter_preimage(const\
    \ std::vector<int> &output) {\n  if (output.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"too many items\");\n  }\n  std::vector<int>\
    \ a;\n  for (int x : output) {\n    if (!a.empty() && a.back() > x) {\n      a.push_back(x);\n\
    \    }\n    a.push_back(x);\n  }\n  return a;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NondecreasingEdgeFilterPreimage.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/NondecreasingEdgeFilterPreimage.hpp.html\n\
    #include <cstddef>\n#include <limits>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\n// Filter emits first entry and each later entry at\
    \ least as large as its immediate predecessor.\ninline std::vector<int> nondecreasing_edge_filter_preimage(const\
    \ std::vector<int> &output) {\n  if (output.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"too many items\");\n  }\n  std::vector<int>\
    \ a;\n  for (int x : output) {\n    if (!a.empty() && a.back() > x) {\n      a.push_back(x);\n\
    \    }\n    a.push_back(x);\n  }\n  return a;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/NondecreasingEdgeFilterPreimage.hpp
  requiredBy:
  - tests/sequence_transforms/range2_03.cpp
  timestamp: '2026-12-27 02:00:25+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/NondecreasingEdgeFilterPreimage.hpp
layout: document
title: "\u524D\u306E\u5024\u4EE5\u4E0A\u306E\u9805\u3060\u3051\u6B8B\u3057\u305F\u51FA\
  \u529B\u304B\u3089\u6700\u77ED\u306E\u5165\u529B\u3092\u4F5C\u308B"
---

先頭と、元列で直前の値以上だった各項だけを順に出力するフィルタがある。指定された出力になる最短の入力列を求める。

## API

`eez::daily::nondecreasing_edge_filter_preimage(output)`

最短の元列。入力出力とも空を許す。 比較は最後の出力ではなく、元列の直前項との比較。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・出力を除き $O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/NondecreasingEdgeFilterPreimage.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(nondecreasing_edge_filter_preimage({4,1,2})==std::vector<int>({4,1,1,2}));
}
~~~

## 成立する理由

隣り合う出力が減少していれば、その間には少なくとも一つ抑制された項がある。減少先の値を一回余分に挿入すると、その複製だけが抑制され次の同値項は出力される。これで各降下に必要な一項だけを挿入する。

**関連問題：** [CF1862B](https://codeforces.com/problemset/problem/1862/B)
