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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SourceAddNondecreasingPlan.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SourceAddNondecreasingPlan.hpp
  bundledCode: "#line 2 \"daily/algorithm/SourceAddNondecreasingPlan.hpp\"\n     \
    \        // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SourceAddNondecreasingPlan.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SourceAddNondecreasingPlan.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <cstdlib>\n\
    #include <limits>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct SourceAddSortPlan {\n  std::vector<std::pair<int,\
    \ int>> steps;\n  std::vector<std::int64_t> values;\n};\ninline SourceAddSortPlan\
    \ source_add_nondecreasing_plan(const std::vector<int> &a) {\n  if (a.size() >\
    \ static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"sequence too long\");\n  }\n  SourceAddSortPlan out{{},\
    \ {a.begin(), a.end()}};\n  if (a.empty() || std::is_sorted(a.begin(), a.end()))\
    \ {\n    return out;\n  }\n  int n = static_cast<int>(a.size()), p = 0;\n  for\
    \ (int i = 1; i < n; ++i) {\n    if (std::llabs(std::int64_t(a[i])) > std::llabs(std::int64_t(a[p])))\
    \ {\n      p = i;\n    }\n  }\n  auto step = [&](int x, int y) {\n    out.steps.emplace_back(x,\
    \ y);\n    out.values[y] += out.values[x];\n  };\n  bool pos = a[p] > 0;\n  for\
    \ (int i = 0; i < n; ++i) {\n    if (pos ? a[i] < 0 : a[i] > 0) {\n      step(p,\
    \ i);\n    }\n  }\n  if (pos) {\n    for (int i = 1; i < n; ++i) {\n      if (out.values[i\
    \ - 1] > out.values[i]) {\n        step(i - 1, i);\n      }\n    }\n  } else {\n\
    \    for (int i = n - 2; i >= 0; --i) {\n      if (out.values[i] > out.values[i\
    \ + 1]) {\n        step(i + 1, i);\n      }\n    }\n  }\n  return out;\n}\n} //\
    \ namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SourceAddNondecreasingPlan.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SourceAddNondecreasingPlan.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <cstdlib>\n\
    #include <limits>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct SourceAddSortPlan {\n  std::vector<std::pair<int,\
    \ int>> steps;\n  std::vector<std::int64_t> values;\n};\ninline SourceAddSortPlan\
    \ source_add_nondecreasing_plan(const std::vector<int> &a) {\n  if (a.size() >\
    \ static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"sequence too long\");\n  }\n  SourceAddSortPlan out{{},\
    \ {a.begin(), a.end()}};\n  if (a.empty() || std::is_sorted(a.begin(), a.end()))\
    \ {\n    return out;\n  }\n  int n = static_cast<int>(a.size()), p = 0;\n  for\
    \ (int i = 1; i < n; ++i) {\n    if (std::llabs(std::int64_t(a[i])) > std::llabs(std::int64_t(a[p])))\
    \ {\n      p = i;\n    }\n  }\n  auto step = [&](int x, int y) {\n    out.steps.emplace_back(x,\
    \ y);\n    out.values[y] += out.values[x];\n  };\n  bool pos = a[p] > 0;\n  for\
    \ (int i = 0; i < n; ++i) {\n    if (pos ? a[i] < 0 : a[i] > 0) {\n      step(p,\
    \ i);\n    }\n  }\n  if (pos) {\n    for (int i = 1; i < n; ++i) {\n      if (out.values[i\
    \ - 1] > out.values[i]) {\n        step(i - 1, i);\n      }\n    }\n  } else {\n\
    \    for (int i = n - 2; i >= 0; --i) {\n      if (out.values[i] > out.values[i\
    \ + 1]) {\n        step(i + 1, i);\n      }\n    }\n  }\n  return out;\n}\n} //\
    \ namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SourceAddNondecreasingPlan.hpp
  requiredBy:
  - tests/sequence_transforms/range2_08.cpp
  timestamp: '2026-12-27 02:27:45+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SourceAddNondecreasingPlan.hpp
layout: document
title: "\u8981\u7D20\u3092\u5225\u306E\u8981\u7D20\u306B\u52A0\u3048\u308B\u64CD\u4F5C\
  \u3067\u975E\u6E1B\u5C11\u5217\u3092\u69CB\u6210\u3059\u308B"
---

整数列で、ある位置の現在値を別の位置へ加算できる。高々 $2N$ 回の加算だけで列を非減少にする具体的な手順を求める。

## API

`eez::daily::source_add_nondecreasing_plan(a)`

0 始まりの `(加算元,加算先)` のリストと 64-bit の最終値列。手数は最少とは限らない。 空列を許す。入力は int、各加算は数学上の整数として 64-bit で実行する。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間・出力込みの領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/SourceAddNondecreasingPlan.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=source_add_nondecreasing_plan({-4,3,-1}); assert(std::is_sorted(p.values.begin(),p.values.end()) && p.steps.size()<=6);
}
~~~

## 成立する理由

絶対値最大の要素を、反対符号の各要素へ足すと全てが同符号になる。非負なら左から、非正なら右から走査して、順序が崩れた隣接対では直前に確定した値を隣へ加える。既に処理した部分を変えず、各辺一回以内で非減少になる。

**関連問題：** [ARC086D](https://atcoder.jp/contests/arc086/tasks/arc086_b)
