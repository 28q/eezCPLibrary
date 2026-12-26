---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_07.cpp
    title: tests/sequence_transforms/range2_07.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BlankGapStampWidth.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BlankGapStampWidth.hpp
  bundledCode: "#line 2 \"daily/algorithm/BlankGapStampWidth.hpp\"\n             //\
    \ https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BlankGapStampWidth.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BlankGapStampWidth.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct GapStampPlan\
    \ {\n  int width, stamps;\n};\ninline GapStampPlan blank_gap_stamp_width(int n,\
    \ const std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (n <\
    \ 0) {\n    throw std::invalid_argument(\"negative length\");\n  }\n  auto sorted\
    \ = a;\n  for (int x : sorted) {\n    if (x < 0 || x >= n) {\n      throw std::invalid_argument(\"\
    blocked point outside line\");\n    }\n  }\n  std::sort(sorted.begin(), sorted.end());\n\
    \  sorted.erase(std::unique(sorted.begin(), sorted.end()), sorted.end());\n  std::vector<int>\
    \ gaps;\n  int start = 0;\n  for (int b : sorted) {\n    if (start < b) {\n  \
    \    gaps.push_back(b - start);\n    }\n    start = b + 1;\n  }\n  if (start <\
    \ n) {\n    gaps.push_back(n - start);\n  }\n  if (gaps.empty()) {\n    return\
    \ {0, 0};\n  }\n  int w = *std::min_element(gaps.begin(), gaps.end()), count =\
    \ 0;\n  for (int len : gaps) {\n    count += 1 + (len - 1) / w;\n  }\n  return\
    \ {w, count};\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BlankGapStampWidth.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BlankGapStampWidth.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct GapStampPlan\
    \ {\n  int width, stamps;\n};\ninline GapStampPlan blank_gap_stamp_width(int n,\
    \ const std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (n <\
    \ 0) {\n    throw std::invalid_argument(\"negative length\");\n  }\n  auto sorted\
    \ = a;\n  for (int x : sorted) {\n    if (x < 0 || x >= n) {\n      throw std::invalid_argument(\"\
    blocked point outside line\");\n    }\n  }\n  std::sort(sorted.begin(), sorted.end());\n\
    \  sorted.erase(std::unique(sorted.begin(), sorted.end()), sorted.end());\n  std::vector<int>\
    \ gaps;\n  int start = 0;\n  for (int b : sorted) {\n    if (start < b) {\n  \
    \    gaps.push_back(b - start);\n    }\n    start = b + 1;\n  }\n  if (start <\
    \ n) {\n    gaps.push_back(n - start);\n  }\n  if (gaps.empty()) {\n    return\
    \ {0, 0};\n  }\n  int w = *std::min_element(gaps.begin(), gaps.end()), count =\
    \ 0;\n  for (int len : gaps) {\n    count += 1 + (len - 1) / w;\n  }\n  return\
    \ {w, count};\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BlankGapStampWidth.hpp
  requiredBy:
  - tests/sequence_transforms/range2_07.cpp
  timestamp: '2026-12-27 02:27:45+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BlankGapStampWidth.hpp
layout: document
title: "\u969C\u5BB3\u306B\u89E6\u308C\u306A\u3044\u5171\u901A\u5E45\u30B9\u30BF\u30F3\
  \u30D7\u3067\u7A7A\u767D\u3092\u57CB\u3081\u308B"
---

列の一部は着色禁止、それ以外はすべて塗る。正の幅を一つ選んで、その同じ幅のスタンプだけを重なりを許して押すときの最少回数を求める。

## API

`eez::daily::blank_gap_stamp_width(length, blocked)`

選んだ共通幅と最少回数。全て禁止位置なら幅 0・0 回。 禁止位置は 0 始まり・順不同・重複可。負の長さ、不正な位置は `invalid_argument`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 禁止点を $B$ 個として時間 $O(B\log B)$、領域 $O(B)$。

## 使用例

~~~cpp
#include "daily/algorithm/BlankGapStampWidth.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=blank_gap_stamp_width(7,{0,3}); assert(p.width==2 && p.stamps==3);
}
~~~

## 成立する理由

正の各空白区間について、スタンプ幅はその区間長を超えられない。最大の合法幅は最小の空白長であり、各区間を覆う回数の下界である長さ割る幅の切り上げは幅が大きいほど小さい。最後だけ重ねればこの下界を実現できる。

**関連問題：** [ABC185D](https://atcoder.jp/contests/abc185/tasks/abc185_d)
