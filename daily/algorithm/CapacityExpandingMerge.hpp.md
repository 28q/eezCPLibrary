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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CapacityExpandingMerge.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CapacityExpandingMerge.hpp
  bundledCode: "#line 2 \"daily/algorithm/CapacityExpandingMerge.hpp\"\n         \
    \    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CapacityExpandingMerge.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CapacityExpandingMerge.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct CapacityMergeStep\
    \ {\n  bool from_second;\n  int index;\n};\n// Zero increases capacity by one;\
    \ positive commands must not exceed current capacity.\ninline std::optional<std::vector<CapacityMergeStep>>\n\
    capacity_expanding_merge(const std::vector<int> &a, const std::vector<int> &b,\
    \ int capacity) {\n  if (capacity < 0) {\n    throw std::invalid_argument(\"negative\
    \ capacity\");\n  }\n  for (const auto *v : {&a, &b}) {\n    if (v->size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n      throw std::length_error(\"too many commands\");\n    }\n    for\
    \ (int x : *v) {\n      if (x < 0) {\n        throw std::invalid_argument(\"negative\
    \ command\");\n      }\n    }\n  }\n  int i = 0, j = 0;\n  std::int64_t cap =\
    \ capacity;\n  std::vector<CapacityMergeStep> out;\n  while (i < static_cast<int>(a.size())\
    \ || j < static_cast<int>(b.size())) {\n    if (i < static_cast<int>(a.size())\
    \ && a[i] <= cap) {\n      out.push_back({false, i});\n      cap += a[i++] ==\
    \ 0;\n    } else if (j < static_cast<int>(b.size()) && b[j] <= cap) {\n      out.push_back({true,\
    \ j});\n      cap += b[j++] == 0;\n    } else {\n      return std::nullopt;\n\
    \    }\n  }\n  return out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CapacityExpandingMerge.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CapacityExpandingMerge.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct CapacityMergeStep\
    \ {\n  bool from_second;\n  int index;\n};\n// Zero increases capacity by one;\
    \ positive commands must not exceed current capacity.\ninline std::optional<std::vector<CapacityMergeStep>>\n\
    capacity_expanding_merge(const std::vector<int> &a, const std::vector<int> &b,\
    \ int capacity) {\n  if (capacity < 0) {\n    throw std::invalid_argument(\"negative\
    \ capacity\");\n  }\n  for (const auto *v : {&a, &b}) {\n    if (v->size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n      throw std::length_error(\"too many commands\");\n    }\n    for\
    \ (int x : *v) {\n      if (x < 0) {\n        throw std::invalid_argument(\"negative\
    \ command\");\n      }\n    }\n  }\n  int i = 0, j = 0;\n  std::int64_t cap =\
    \ capacity;\n  std::vector<CapacityMergeStep> out;\n  while (i < static_cast<int>(a.size())\
    \ || j < static_cast<int>(b.size())) {\n    if (i < static_cast<int>(a.size())\
    \ && a[i] <= cap) {\n      out.push_back({false, i});\n      cap += a[i++] ==\
    \ 0;\n    } else if (j < static_cast<int>(b.size()) && b[j] <= cap) {\n      out.push_back({true,\
    \ j});\n      cap += b[j++] == 0;\n    } else {\n      return std::nullopt;\n\
    \    }\n  }\n  return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CapacityExpandingMerge.hpp
  requiredBy:
  - tests/sequence_transforms/range2_03.cpp
  timestamp: '2026-12-27 02:00:25+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CapacityExpandingMerge.hpp
layout: document
title: "0\u306E\u51FA\u73FE\u3067\u8A31\u5BB9\u4E0A\u9650\u304C\u5897\u3048\u308B\u4E8C\
  \u5217\u306E\u9806\u5E8F\u4ED8\u304D\u30DE\u30FC\u30B8"
---

二つの命令列を各列内の順序を保ってマージする。0は容量を1増やし、正の値は現在の容量以下の場合に限り実行できる。全命令を並べる順を求める。

## API

`eez::daily::capacity_expanding_merge(a,b,capacity)`

実行可能な元列識別子 `from_second` と `index` の列。不能なら `nullopt`。 初期容量と命令は非負。正の命令を処理しても容量は消費しない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N+M)$ 時間・出力を除き $O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/CapacityExpandingMerge.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto x=capacity_expanding_merge({3},{0,0},1);
    assert(x && x->size()==3 && !x->back().from_second);
}
~~~

## 成立する理由

どの合法な先頭命令も他方を妨げない。ある完了列でその命令を先頭に動かしても、追い越される反対側の命令が観測する容量は減らず、同じ列の順序も保つ。両方の先頭が使えなければ次の一手はない。

**関連問題：** [CF1547C](https://codeforces.com/problemset/problem/1547/C)
