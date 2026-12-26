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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/EqualEndpointRepaintCount.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualEndpointRepaintCount.hpp
  bundledCode: "#line 2 \"daily/algorithm/EqualEndpointRepaintCount.hpp\"\n      \
    \       // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualEndpointRepaintCount.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/EqualEndpointRepaintCount.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline int equal_endpoint_repaint_count(const std::vector<int> &a, int mod)\
    \ {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (mod\
    \ <= 0) {\n    throw std::invalid_argument(\"positive modulus required\");\n \
    \ }\n  std::map<int, int> last;\n  int total = 1 % mod;\n  for (std::size_t i\
    \ = 0; i < a.size(); ++i) {\n    if (i && a[i] == a[i - 1]) {\n      continue;\n\
    \    }\n    auto &old = last[a[i]];\n    total = static_cast<int>((std::int64_t(total)\
    \ + old) % mod);\n    old = total;\n  }\n  return total;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualEndpointRepaintCount.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/EqualEndpointRepaintCount.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline int equal_endpoint_repaint_count(const std::vector<int> &a, int mod)\
    \ {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (mod\
    \ <= 0) {\n    throw std::invalid_argument(\"positive modulus required\");\n \
    \ }\n  std::map<int, int> last;\n  int total = 1 % mod;\n  for (std::size_t i\
    \ = 0; i < a.size(); ++i) {\n    if (i && a[i] == a[i - 1]) {\n      continue;\n\
    \    }\n    auto &old = last[a[i]];\n    total = static_cast<int>((std::int64_t(total)\
    \ + old) % mod);\n    old = total;\n  }\n  return total;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/EqualEndpointRepaintCount.hpp
  requiredBy:
  - tests/sequence_transforms/range2_08.cpp
  timestamp: '2026-12-27 02:27:45+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/EqualEndpointRepaintCount.hpp
layout: document
title: "\u540C\u8272\u4E21\u7AEF\u306E\u5185\u90E8\u3092\u5857\u3063\u3066\u4F5C\u308C\
  \u308B\u914D\u8272\u306E\u7DCF\u6570\u3092\u6C42\u3081\u308B"
---

同じ色の二点を選ぶと、その間の全点をその色に塗れる。この操作を任意回行って到達できる、異なる最終配色の個数を求める。

## API

`eez::daily::equal_endpoint_repaint_count(a, mod)`

配色数を指定された正整数で割った余り。操作列自体は数えない。 各色は任意の int。空列は一通り。非正の法は `invalid_argument`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 色数を $D$ として時間 $O(N\log(D+2))$、領域 $O(D)$。

## 使用例

~~~cpp
#include "daily/algorithm/EqualEndpointRepaintCount.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(equal_endpoint_repaint_count({1,2,1,2,2},1000000007)==3);
}
~~~

## 成立する理由

隣接同色は後で別の色に分かれないので一つに圧縮する。色 $c$ の末尾を追加すると、直前の点が元色のままの最終配色は従来の通り。一方で直前の点も $c$ になるには、直近の元の $c$ までの間を全て $c$ でつなぐ必要がある。後者は直近の $c$ で終わる接頭辞の配色と一対一で、両群は直前の色で区別できる。

**関連問題：** [AGC031B](https://atcoder.jp/contests/agc031/tasks/agc031_b)
