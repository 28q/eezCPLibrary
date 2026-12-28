---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_34.cpp
    title: tests/multiset_expansion_34.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_34_samples.cpp
    title: tests/multiset_expansion_34_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/StationCapacityReportCheck.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StationCapacityReportCheck.hpp
  bundledCode: "#line 2 \"daily/algorithm/StationCapacityReportCheck.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/StationCapacityReportCheck.hpp.html\n\
    #include <array>\n#include <cstddef>\n#include <cstdint>\n#include <optional>\n\
    #include <span>\n\nnamespace eez::daily {\ninline std::optional<std::size_t>\n\
    station_capacity_report_check(std::uint64_t cap, std::span<const std::array<std::uint64_t,\
    \ 3>> r) {\n    std::uint64_t s = 0;\n    for (std::size_t i = 0; i < r.size();\
    \ ++i) {\n        auto [leave, enter, wait] = r[i];\n        if (leave > s ||\
    \ enter > cap - (s - leave))\n            return i;\n        s = s - leave + enter;\n\
    \        if ((wait && s < cap) || (i + 1 == r.size() && (s || wait)))\n      \
    \      return i;\n    }\n    return std::nullopt;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StationCapacityReportCheck.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/StationCapacityReportCheck.hpp.html\n\
    #include <array>\n#include <cstddef>\n#include <cstdint>\n#include <optional>\n\
    #include <span>\n\nnamespace eez::daily {\ninline std::optional<std::size_t>\n\
    station_capacity_report_check(std::uint64_t cap, std::span<const std::array<std::uint64_t,\
    \ 3>> r) {\n    std::uint64_t s = 0;\n    for (std::size_t i = 0; i < r.size();\
    \ ++i) {\n        auto [leave, enter, wait] = r[i];\n        if (leave > s ||\
    \ enter > cap - (s - leave))\n            return i;\n        s = s - leave + enter;\n\
    \        if ((wait && s < cap) || (i + 1 == r.size() && (s || wait)))\n      \
    \      return i;\n    }\n    return std::nullopt;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/StationCapacityReportCheck.hpp
  requiredBy:
  - tests/multiset_expansion_34_samples.cpp
  - tests/multiset_expansion_34.cpp
  timestamp: '2026-12-28 18:17:03+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/StationCapacityReportCheck.hpp
layout: document
title: "\u4E57\u964D\u4EBA\u6570\u3068\u4E57\u308A\u6B8B\u3057\u306E\u99C5\u5225\u8A18\
  \u9332\u304B\u3089\u3001\u6700\u521D\u306B\u77DB\u76FE\u3059\u308B\u99C5\u3092\u6C42\
  \u3081\u308B"
---

定員一定、初終点は空車とする。駅ごとの降車・乗車・待機の順に記録が与えられる。満員以外の待機と終点の待機は禁止する。 全駅の記録が有効なら空、それ以外は最初の矛盾駅を返す。

## API

`station_capacity_report_check(cap,reports)`。要素は{降車,乗車,待機}で非負64ビット。

~~~cpp
#include "daily/algorithm/StationCapacityReportCheck.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::array<std::uint64_t,3>>r{ {0,2,1},{2,0,0} };assert(!station_capacity_report_check(2,r));
}
~~~

## 正当性と計算量

降車は現乗車数以下、乗車は降車後の空席以下でなければならない。待機と空席が両立しないこと、終点で待機・乗客が残らないことを確かめれば各記録を順に再現できる。

駅数 $N$ に対して時間 $O(N)$、空間 $O(1)$。
