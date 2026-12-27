---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_27.cpp
    title: tests/multiset_expansion_27.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_27_samples.cpp
    title: tests/multiset_expansion_27_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DailyReceiptExtrema.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DailyReceiptExtrema.hpp
  bundledCode: "#line 2 \"daily/algorithm/DailyReceiptExtrema.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DailyReceiptExtrema.hpp.html\n\
    #include <cstdint>\n#include <iterator>\n#include <optional>\n#include <set>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct ReceiptSettlement {\n    std::uint64_t total;\n    std::vector<std::uint32_t>\
    \ daily;\n};\ninline std::optional<ReceiptSettlement>\ndaily_receipt_extrema(std::span<const\
    \ std::vector<std::uint32_t>> days) {\n    if (days.size() > 1000000)\n      \
    \  throw std::length_error(\"day count\");\n    std::multiset<std::uint32_t> pending;\n\
    \    ReceiptSettlement z{0, {}};\n    for (const auto &d : days) {\n        pending.insert(d.begin(),\
    \ d.end());\n        if (pending.size() < 2)\n            return std::nullopt;\n\
    \        auto lo = pending.begin(), hi = std::prev(pending.end());\n        auto\
    \ cost = *hi - *lo;\n        z.total += cost;\n        z.daily.push_back(cost);\n\
    \        pending.erase(lo);\n        pending.erase(hi);\n    }\n    return z;\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DailyReceiptExtrema.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DailyReceiptExtrema.hpp.html\n\
    #include <cstdint>\n#include <iterator>\n#include <optional>\n#include <set>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct ReceiptSettlement {\n    std::uint64_t total;\n    std::vector<std::uint32_t>\
    \ daily;\n};\ninline std::optional<ReceiptSettlement>\ndaily_receipt_extrema(std::span<const\
    \ std::vector<std::uint32_t>> days) {\n    if (days.size() > 1000000)\n      \
    \  throw std::length_error(\"day count\");\n    std::multiset<std::uint32_t> pending;\n\
    \    ReceiptSettlement z{0, {}};\n    for (const auto &d : days) {\n        pending.insert(d.begin(),\
    \ d.end());\n        if (pending.size() < 2)\n            return std::nullopt;\n\
    \        auto lo = pending.begin(), hi = std::prev(pending.end());\n        auto\
    \ cost = *hi - *lo;\n        z.total += cost;\n        z.daily.push_back(cost);\n\
    \        pending.erase(lo);\n        pending.erase(hi);\n    }\n    return z;\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DailyReceiptExtrema.hpp
  requiredBy:
  - tests/multiset_expansion_27_samples.cpp
  - tests/multiset_expansion_27.cpp
  timestamp: '2026-12-27 18:38:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DailyReceiptExtrema.hpp
layout: document
title: "\u8FFD\u52A0\u3055\u308C\u305F\u4F1D\u7968\u3068\u524D\u65E5\u6B8B\u9AD8\u304B\
  \u3089\u6700\u5927\u30FB\u6700\u5C0F\u306E\u4E8C\u679A\u3092\u7CBE\u7B97\u3057\u7D9A\
  \u3051\u308B"
---

営業日ごとに伝票を追加する。その時点で残っている伝票の最大額と最小額を一枚ずつ除き、その差を支払う。残りは翌日に持ち越す。 日別の支払差と総額を返す。精算時に伝票が二枚未満なら解なし。

## API

`daily_receipt_extrema(days)`。各日の入金列と各額は非負32ビット。日の上限100万。同額の二枚も精算できる。

~~~cpp
#include "daily/algorithm/DailyReceiptExtrema.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::vector<std::uint32_t>> d{ {1,8,10},{5} }; auto z=daily_receipt_extrema(d); assert(z && z->total==12);
}
~~~

## 正当性と計算量

金額順の多重集合が未精算の全伝票を表す。新しい伝票を加えて両端の一枚ずつを除けば、同額や過日の伝票も含めて規則通りである。

日数 $D$、伝票総数 $T$ で時間 $O((T+D)\log(T+1))$、空間 $O(T+D)$。
