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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwoSpacingColoringCount.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoSpacingColoringCount.hpp
  bundledCode: "#line 2 \"daily/algorithm/TwoSpacingColoringCount.hpp\"\n        \
    \     // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoSpacingColoringCount.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TwoSpacingColoringCount.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline int\
    \ two_spacing_coloring_count(const std::vector<std::uint64_t> &a, std::uint64_t\
    \ ga,\n                                      std::uint64_t gb, int mod) {\n  if\
    \ (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n\
    \    throw std::length_error(\"sequence too long\");\n  }\n  if (mod <= 0 || !std::is_sorted(a.begin(),\
    \ a.end())) {\n    throw std::invalid_argument(\"invalid modulus or unsorted coordinates\"\
    );\n  }\n  if (a.empty()) {\n    return 1 % mod;\n  }\n  struct Totals {\n   \
    \ int mod;\n    std::size_t start;\n    std::vector<int> p;\n    int get(std::size_t\
    \ count) const {\n      auto j = std::min(count, p.size() - 1);\n      if (j <=\
    \ start) {\n        return 0;\n      }\n      return static_cast<int>((std::int64_t(p[j])\
    \ - p[start] + mod) % mod);\n    }\n    void clear() { start = p.size() - 1; }\n\
    \    void append(int x) { p.push_back(static_cast<int>((std::int64_t(p.back())\
    \ + x) % mod)); }\n  };\n  Totals x{mod, 0, {0, 1 % mod}}, y = x;\n  std::size_t\
    \ pa = 0, pb = 0;\n  for (std::size_t i = 1; i < a.size(); ++i) {\n    while (pa\
    \ < i && a[i] - a[pa] >= ga) {\n      ++pa;\n    }\n    while (pb < i && a[i]\
    \ - a[pb] >= gb) {\n      ++pb;\n    }\n    int newx = y.get(pa + 1), newy = x.get(pb\
    \ + 1);\n    if (a[i] - a[i - 1] < ga) {\n      x.clear();\n    }\n    if (a[i]\
    \ - a[i - 1] < gb) {\n      y.clear();\n    }\n    x.append(newx);\n    y.append(newy);\n\
    \  }\n  return static_cast<int>((std::int64_t(x.get(a.size())) + y.get(a.size()))\
    \ % mod);\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoSpacingColoringCount.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TwoSpacingColoringCount.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline int\
    \ two_spacing_coloring_count(const std::vector<std::uint64_t> &a, std::uint64_t\
    \ ga,\n                                      std::uint64_t gb, int mod) {\n  if\
    \ (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n\
    \    throw std::length_error(\"sequence too long\");\n  }\n  if (mod <= 0 || !std::is_sorted(a.begin(),\
    \ a.end())) {\n    throw std::invalid_argument(\"invalid modulus or unsorted coordinates\"\
    );\n  }\n  if (a.empty()) {\n    return 1 % mod;\n  }\n  struct Totals {\n   \
    \ int mod;\n    std::size_t start;\n    std::vector<int> p;\n    int get(std::size_t\
    \ count) const {\n      auto j = std::min(count, p.size() - 1);\n      if (j <=\
    \ start) {\n        return 0;\n      }\n      return static_cast<int>((std::int64_t(p[j])\
    \ - p[start] + mod) % mod);\n    }\n    void clear() { start = p.size() - 1; }\n\
    \    void append(int x) { p.push_back(static_cast<int>((std::int64_t(p.back())\
    \ + x) % mod)); }\n  };\n  Totals x{mod, 0, {0, 1 % mod}}, y = x;\n  std::size_t\
    \ pa = 0, pb = 0;\n  for (std::size_t i = 1; i < a.size(); ++i) {\n    while (pa\
    \ < i && a[i] - a[pa] >= ga) {\n      ++pa;\n    }\n    while (pb < i && a[i]\
    \ - a[pb] >= gb) {\n      ++pb;\n    }\n    int newx = y.get(pa + 1), newy = x.get(pb\
    \ + 1);\n    if (a[i] - a[i - 1] < ga) {\n      x.clear();\n    }\n    if (a[i]\
    \ - a[i - 1] < gb) {\n      y.clear();\n    }\n    x.append(newx);\n    y.append(newy);\n\
    \  }\n  return static_cast<int>((std::int64_t(x.get(a.size())) + y.get(a.size()))\
    \ % mod);\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TwoSpacingColoringCount.hpp
  requiredBy:
  - tests/sequence_transforms/range2_08.cpp
  timestamp: '2026-12-27 02:27:45+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwoSpacingColoringCount.hpp
layout: document
title: "\u8272\u3054\u3068\u306B\u7570\u306A\u308B\u9593\u9694\u4E0B\u9650\u3067\u4E8C\
  \u8272\u306B\u5206\u3051\u308B\u65B9\u6CD5\u3092\u6570\u3048\u308B"
---

整列済みの座標をすべて二色に分ける。同じ色を選んだどの二点も、第一色なら距離 $A$ 以上、第二色なら $B$ 以上離す。可能な色列の個数を求める。

## API

`eez::daily::two_spacing_coloring_count(coordinates, gap_a, gap_b, mod)`

色列の個数を指定された正整数で割った余り。両色は区別し、片方が空でもよい。 座標と距離は `uint64_t`。同座標も許す。順序違反または非正の法は `invalid_argument`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間・領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/TwoSpacingColoringCount.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(two_spacing_coloring_count({0,1,2},2,2,100)==2);
}
~~~

## 成立する理由

現在点を第一色にした場合、状態には第二色の最後の点だけを残す。同色を続けられないときはこの側の状態を全消去し、色を切り替える場合は以前の第一色が十分遠い状態の接頭和を加える。もう一色も対称である。整列座標に対する境界は単調なので二本のポインタで更新できる。

**関連問題：** [AGC009C](https://atcoder.jp/contests/agc009/tasks/agc009_c)
