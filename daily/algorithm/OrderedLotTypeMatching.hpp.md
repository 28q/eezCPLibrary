---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_23.cpp
    title: tests/multiset_expansion_23.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_23_samples.cpp
    title: tests/multiset_expansion_23_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedLotTypeMatching.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedLotTypeMatching.hpp
  bundledCode: "#line 2 \"daily/algorithm/OrderedLotTypeMatching.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedLotTypeMatching.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct TypedShipmentLot\
    \ {\n    std::uint64_t count;\n    std::int32_t type;\n};\ninline std::uint64_t\
    \ ordered_lot_type_matches(std::span<const TypedShipmentLot> a,\n            \
    \                                  std::span<const TypedShipmentLot> b) {\n  \
    \  using U = std::uint64_t;\n    for (auto v : {a, b}) {\n        if (v.size()\
    \ > 120)\n            throw std::length_error(\"lot count\");\n        for (auto\
    \ p : v)\n            if (p.count > 100000000000000ULL)\n                throw\
    \ std::out_of_range(\"lot quantity\");\n    }\n    std::vector<std::vector<U>>\
    \ d(a.size() + 1, std::vector<U>(b.size() + 1));\n    for (std::size_t i = 1;\
    \ i <= a.size(); ++i)\n        for (std::size_t j = 1; j <= b.size(); ++j) {\n\
    \            auto &z = d[i][j];\n            z = std::max(d[i - 1][j], d[i][j\
    \ - 1]);\n            auto t = a[i - 1].type;\n            if (t != b[j - 1].type)\n\
    \                continue;\n            U x = 0;\n            for (auto p = i;\
    \ p--;) {\n                if (a[p].type != t)\n                    continue;\n\
    \                x += a[p].count;\n                U y = 0;\n                for\
    \ (auto q = j; q--;) {\n                    if (b[q].type != t)\n            \
    \            continue;\n                    y += b[q].count;\n               \
    \     z = std::max(z, d[p][q] + std::min(x, y));\n                }\n        \
    \    }\n        }\n    return d.back().back();\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedLotTypeMatching.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedLotTypeMatching.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct TypedShipmentLot\
    \ {\n    std::uint64_t count;\n    std::int32_t type;\n};\ninline std::uint64_t\
    \ ordered_lot_type_matches(std::span<const TypedShipmentLot> a,\n            \
    \                                  std::span<const TypedShipmentLot> b) {\n  \
    \  using U = std::uint64_t;\n    for (auto v : {a, b}) {\n        if (v.size()\
    \ > 120)\n            throw std::length_error(\"lot count\");\n        for (auto\
    \ p : v)\n            if (p.count > 100000000000000ULL)\n                throw\
    \ std::out_of_range(\"lot quantity\");\n    }\n    std::vector<std::vector<U>>\
    \ d(a.size() + 1, std::vector<U>(b.size() + 1));\n    for (std::size_t i = 1;\
    \ i <= a.size(); ++i)\n        for (std::size_t j = 1; j <= b.size(); ++j) {\n\
    \            auto &z = d[i][j];\n            z = std::max(d[i - 1][j], d[i][j\
    \ - 1]);\n            auto t = a[i - 1].type;\n            if (t != b[j - 1].type)\n\
    \                continue;\n            U x = 0;\n            for (auto p = i;\
    \ p--;) {\n                if (a[p].type != t)\n                    continue;\n\
    \                x += a[p].count;\n                U y = 0;\n                for\
    \ (auto q = j; q--;) {\n                    if (b[q].type != t)\n            \
    \            continue;\n                    y += b[q].count;\n               \
    \     z = std::max(z, d[p][q] + std::min(x, y));\n                }\n        \
    \    }\n        }\n    return d.back().back();\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/OrderedLotTypeMatching.hpp
  requiredBy:
  - tests/multiset_expansion_23.cpp
  - tests/multiset_expansion_23_samples.cpp
  timestamp: '2026-12-27 18:11:16+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OrderedLotTypeMatching.hpp
layout: document
title: "\u7A2E\u985E\u3068\u500B\u6570\u3067\u307E\u3068\u3081\u305F\u4E8C\u672C\u306E\
  \u51FA\u8377\u5217\u3092\u9806\u306B\u7A81\u304D\u5408\u308F\u305B\u3001\u540C\u7A2E\
  \u306E\u5BFE\u3092\u6700\u591A\u306B\u3059\u308B"
---

二本の列の各ロットには種類と個数がある。一部を捨てられるが並び替えはできず、同じ種類の品どうしを一対にする。 作れる対の最大個数を、ロットを個品へ展開せず返す。

## API

`ordered_lot_type_matches(a,b)`。種類は任意の符号付き32ビット整数。片側120ロット以下、各ロット最大 $10^{14}$ 個。

~~~cpp
#include "daily/algorithm/OrderedLotTypeMatching.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<TypedShipmentLot> a{ {3,2},{1,7},{4,2} },b{ {5,2} }; assert(ordered_lot_type_matches(a,b)==5);
}
~~~

## 正当性と計算量

接頭辞DPで末尾ロットを片方捨てるか、両端が同種のとき最後に続けて対にする同種品群の開始境界二つを列挙する。境界以後のその種類の小さい方の個数だけを対にできる。最適解の最後の同種連続部分以前のロットはこの接頭辞DPに含まれる。最後の群とその直前は別種類なので境界はロットの切れ目に置ける。

ロット数 $N,M$ に対し時間 $O(N^2M^2)$、空間 $O(NM)$。
