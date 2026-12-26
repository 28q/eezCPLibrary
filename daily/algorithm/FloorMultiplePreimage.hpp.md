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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FloorMultiplePreimage.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FloorMultiplePreimage.hpp
  bundledCode: "#line 2 \"daily/algorithm/FloorMultiplePreimage.hpp\"\n          \
    \   // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FloorMultiplePreimage.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FloorMultiplePreimage.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::optional<std::pair<std::uint64_t, std::uint64_t>>\n\
    floor_multiple_preimage(const std::vector<std::uint64_t> &a, std::uint64_t lo,\
    \ std::uint64_t hi,\n                        std::uint64_t cap) {\n  if (a.size()\
    \ > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"sequence too long\");\n  }\n  if (lo > hi || std::find(a.begin(),\
    \ a.end(), 0) != a.end()) {\n    throw std::invalid_argument(\"invalid goal or\
    \ zero unit\");\n  }\n  hi = std::min(hi, cap);\n  if (lo > hi) {\n    return\
    \ std::nullopt;\n  }\n  for (auto it = a.rbegin(); it != a.rend(); ++it) {\n \
    \   auto d = *it, first = lo / d + (lo % d != 0), last = hi / d;\n    if (first\
    \ > last) {\n      return std::nullopt;\n    }\n    lo = first * d;\n    auto\
    \ base = last * d;\n    hi = base + std::min(cap - base, d - 1);\n  }\n  return\
    \ std::pair(lo, hi);\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FloorMultiplePreimage.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FloorMultiplePreimage.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::optional<std::pair<std::uint64_t, std::uint64_t>>\n\
    floor_multiple_preimage(const std::vector<std::uint64_t> &a, std::uint64_t lo,\
    \ std::uint64_t hi,\n                        std::uint64_t cap) {\n  if (a.size()\
    \ > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"sequence too long\");\n  }\n  if (lo > hi || std::find(a.begin(),\
    \ a.end(), 0) != a.end()) {\n    throw std::invalid_argument(\"invalid goal or\
    \ zero unit\");\n  }\n  hi = std::min(hi, cap);\n  if (lo > hi) {\n    return\
    \ std::nullopt;\n  }\n  for (auto it = a.rbegin(); it != a.rend(); ++it) {\n \
    \   auto d = *it, first = lo / d + (lo % d != 0), last = hi / d;\n    if (first\
    \ > last) {\n      return std::nullopt;\n    }\n    lo = first * d;\n    auto\
    \ base = last * d;\n    hi = base + std::min(cap - base, d - 1);\n  }\n  return\
    \ std::pair(lo, hi);\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/FloorMultiplePreimage.hpp
  requiredBy:
  - tests/sequence_transforms/range2_08.cpp
  timestamp: '2026-12-27 02:27:45+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FloorMultiplePreimage.hpp
layout: document
title: "\u9806\u306B\u6307\u5B9A\u500D\u6570\u3078\u5207\u308A\u4E0B\u3052\u3066\u76EE\
  \u6A19\u7BC4\u56F2\u306B\u5165\u308B\u521D\u671F\u5024\u3092\u6C42\u3081\u308B"
---

非負整数を、指定順に各単位の倍数へ切り下げる。最終値が指定閉区間に入るような、上限以下の初期値をすべて求める。

## API

`eez::daily::floor_multiple_preimage(units, goal_lo, goal_hi, cap)`

該当初期値の閉区間。存在しない場合は `nullopt`。 全量は `uint64_t`。単位 0 や逆順の目標区間は `invalid_argument`。上限は初期値を含め各値に適用できる。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間 $O(N)$、補助領域 $O(1)$。

## 使用例

~~~cpp
#include "daily/algorithm/FloorMultiplePreimage.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=floor_multiple_preimage({3,2},2,2,100); assert(p && p->first==3 && p->second==5);
}
~~~

## 成立する理由

一段戻すと、目標区間内の最小の倍数から最大の倍数＋単位−1 までがちょうど逆像になる。区間内に倍数がなければ空。全操作は非増加なので、初期値上限を毎段反映してよい。加算が上限を超えるか先に判定して 64-bit の折り返しを避ける。

**関連問題：** [AGC020B](https://atcoder.jp/contests/agc020/tasks/agc020_b)
