---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_20.cpp
    title: tests/multiset_expansion_20.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_20_samples.cpp
    title: tests/multiset_expansion_20_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FlexibleDayFarePasses.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FlexibleDayFarePasses.hpp
  bundledCode: "#line 2 \"daily/algorithm/FlexibleDayFarePasses.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/FlexibleDayFarePasses.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <numeric>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct FlexibleFarePlan {\n    std::uint64_t cost;\n    std::size_t booklets;\n\
    \    std::vector<std::size_t> covered;\n};\ninline FlexibleFarePlan flexible_day_fare_passes(std::span<const\
    \ std::uint32_t> fares, std::size_t d,\n                                     \
    \            std::uint64_t price) {\n    if (!d || fares.size() > 1000000)\n \
    \       throw std::invalid_argument(\"positive pass size, <=1e6 days\");\n   \
    \ std::vector<std::size_t> ix(fares.size());\n    std::iota(ix.begin(), ix.end(),\
    \ std::size_t(0));\n    std::sort(ix.begin(), ix.end(), [&](auto i, auto j) {\
    \ return fares[i] > fares[j]; });\n    FlexibleFarePlan z{0, 0, {}};\n    for\
    \ (std::size_t i = 0; i < ix.size();) {\n        std::size_t end = i + std::min(d,\
    \ ix.size() - i);\n        std::uint64_t sum = 0;\n        for (auto j = i; j\
    \ < end; ++j)\n            sum += fares[ix[j]];\n        if (sum > price) {\n\
    \            z.cost += price;\n            ++z.booklets;\n            z.covered.insert(z.covered.end(),\
    \ ix.begin() + i, ix.begin() + end);\n        } else\n            z.cost += sum;\n\
    \        i = end;\n    }\n    return z;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FlexibleDayFarePasses.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FlexibleDayFarePasses.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <numeric>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct FlexibleFarePlan {\n    std::uint64_t cost;\n    std::size_t booklets;\n\
    \    std::vector<std::size_t> covered;\n};\ninline FlexibleFarePlan flexible_day_fare_passes(std::span<const\
    \ std::uint32_t> fares, std::size_t d,\n                                     \
    \            std::uint64_t price) {\n    if (!d || fares.size() > 1000000)\n \
    \       throw std::invalid_argument(\"positive pass size, <=1e6 days\");\n   \
    \ std::vector<std::size_t> ix(fares.size());\n    std::iota(ix.begin(), ix.end(),\
    \ std::size_t(0));\n    std::sort(ix.begin(), ix.end(), [&](auto i, auto j) {\
    \ return fares[i] > fares[j]; });\n    FlexibleFarePlan z{0, 0, {}};\n    for\
    \ (std::size_t i = 0; i < ix.size();) {\n        std::size_t end = i + std::min(d,\
    \ ix.size() - i);\n        std::uint64_t sum = 0;\n        for (auto j = i; j\
    \ < end; ++j)\n            sum += fares[ix[j]];\n        if (sum > price) {\n\
    \            z.cost += price;\n            ++z.booklets;\n            z.covered.insert(z.covered.end(),\
    \ ix.begin() + i, ix.begin() + end);\n        } else\n            z.cost += sum;\n\
    \        i = end;\n    }\n    return z;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/FlexibleDayFarePasses.hpp
  requiredBy:
  - tests/multiset_expansion_20_samples.cpp
  - tests/multiset_expansion_20.cpp
  timestamp: '2026-12-27 17:38:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FlexibleDayFarePasses.hpp
layout: document
title: "\u9023\u7D9A\u3067\u306A\u304F\u3066\u3088\u3044\u65E5\u3092\u675F\u306D\u3066\
  \u56DE\u6570\u5238\u3092\u4F7F\u3044\u3001\u7DCF\u904B\u8CC3\u3092\u6700\u5C0F\u5316\
  \u3059\u308B"
---

日ごとの運賃が与えられる。回数券一冊を定価で買うと任意の $D$ 日までの運賃を無料にできる。冊数制限はなく、残りの日は通常運賃を払う。 最小支払額、必要最少冊数、その冊数で無料にする日の元添字を返す。

## API

`flexible_day_fare_passes(fares,d,price)`。日運賃は非負32ビット、日数100万以下、$D>0$。節約額0なら買わず、最後の一冊は使い切らなくてよい。

~~~cpp
#include "daily/algorithm/FlexibleDayFarePasses.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{1,9,2,7}; auto p=flexible_day_fare_passes(a,2,10); assert(p.cost==13 && p.booklets==1);
}
~~~

## 正当性と計算量

冊数を固定すれば無料枠は運賃の高い日から埋めるのが最適。降順に $D$ 件ずつ区切ると一冊あたりの節約前運賃は単調非増加なので、合計が券価格を上回るグループでのみ購入する。

時間 $O(N\log N)$、空間 $O(N)$。
