---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_11.cpp
    title: tests/sequence_transforms/range2_11.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SingleEditTurningPoints.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleEditTurningPoints.hpp
  bundledCode: "#line 2 \"daily/algorithm/SingleEditTurningPoints.hpp\"\n        \
    \     // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleEditTurningPoints.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SingleEditTurningPoints.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct TurningPointEdit {\n  int\
    \ count, index, value;\n};\ninline TurningPointEdit single_edit_turning_points(std::vector<int>\
    \ a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  int n =\
    \ (int)a.size();\n  auto turn = [&](int i) {\n    return i > 0 && i + 1 < n &&\n\
    \           ((a[i] > a[i - 1] && a[i] > a[i + 1]) || (a[i] < a[i - 1] && a[i]\
    \ < a[i + 1]));\n  };\n  int initial = 0;\n  for (int i = 1; i + 1 < n; ++i) {\n\
    \    initial += turn(i);\n  }\n  TurningPointEdit answer{initial, -1, 0};\n  for\
    \ (int i = 0; i < n; ++i) {\n    int old = a[i], before = turn(i - 1) + turn(i)\
    \ + turn(i + 1);\n    for (int j : {i - 1, i + 1}) {\n      if (j >= 0 && j <\
    \ n) {\n        a[i] = a[j];\n        int val = initial - before + turn(i - 1)\
    \ + turn(i) + turn(i + 1);\n        if (val < answer.count) {\n          answer\
    \ = {val, i, a[i]};\n        }\n      }\n    }\n    a[i] = old;\n  }\n  return\
    \ answer;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleEditTurningPoints.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SingleEditTurningPoints.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct TurningPointEdit {\n  int\
    \ count, index, value;\n};\ninline TurningPointEdit single_edit_turning_points(std::vector<int>\
    \ a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  int n =\
    \ (int)a.size();\n  auto turn = [&](int i) {\n    return i > 0 && i + 1 < n &&\n\
    \           ((a[i] > a[i - 1] && a[i] > a[i + 1]) || (a[i] < a[i - 1] && a[i]\
    \ < a[i + 1]));\n  };\n  int initial = 0;\n  for (int i = 1; i + 1 < n; ++i) {\n\
    \    initial += turn(i);\n  }\n  TurningPointEdit answer{initial, -1, 0};\n  for\
    \ (int i = 0; i < n; ++i) {\n    int old = a[i], before = turn(i - 1) + turn(i)\
    \ + turn(i + 1);\n    for (int j : {i - 1, i + 1}) {\n      if (j >= 0 && j <\
    \ n) {\n        a[i] = a[j];\n        int val = initial - before + turn(i - 1)\
    \ + turn(i) + turn(i + 1);\n        if (val < answer.count) {\n          answer\
    \ = {val, i, a[i]};\n        }\n      }\n    }\n    a[i] = old;\n  }\n  return\
    \ answer;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SingleEditTurningPoints.hpp
  requiredBy:
  - tests/sequence_transforms/range2_11.cpp
  timestamp: '2026-12-27 02:47:34+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SingleEditTurningPoints.hpp
layout: document
title: "\u4E00\u70B9\u7F6E\u63DB\u3067\u53B3\u5BC6\u306A\u5C71\u3068\u8C37\u3092\u6700\
  \u5C11\u306B\u3059\u308B"
---

整数列の高々一箇所を任意の整数に置き換える。隣接二要素の双方より大きいか双方より小さい内点の個数を最小化する。

## API

`eez::daily::single_edit_turning_points(a)`

最小個数と置換する位置・値（変更不要なら位置は `-1`）。 端は極値に数えない。複数解のうち一つを返す。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間、作業列 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/SingleEditTurningPoints.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=single_edit_turning_points({1,3,1,3,1}); assert(p.count==0 && p.index==2 && p.value==3);
}
~~~

## 成立する理由

変更の影響は隣を含む三つの内点だけ。新しい値が両隣の間ならどちらかの境界へ動かしても極値を増やさず、外にあるときは近い境界まで戻せる。したがって左右隣の値のみを試せばよい。

**関連問題：** [CF1467B](https://codeforces.com/problemset/problem/1467/B)
