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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/HomogeneousDistrictBooths.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/HomogeneousDistrictBooths.hpp
  bundledCode: "#line 2 \"daily/algorithm/HomogeneousDistrictBooths.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/HomogeneousDistrictBooths.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <optional>\n#include <span>\n\
    #include <stdexcept>\n\nnamespace eez::daily {\ninline std::optional<std::uint32_t>\
    \ homogeneous_district_booths(std::span<const std::uint32_t> p,\n            \
    \                                                    std::uint64_t b) {\n    if\
    \ (p.size() > 1000000)\n        throw std::length_error(\"districts\");\n    if\
    \ (p.empty()) {\n        if (b)\n            return std::nullopt;\n        return\
    \ 0;\n    }\n    if (b < p.size())\n        return std::nullopt;\n    auto hi\
    \ = *std::max_element(p.begin(), p.end());\n    unsigned lo = hi ? 1 : 0;\n  \
    \  while (lo < hi) {\n        auto m = lo + (hi - lo) / 2;\n        std::uint64_t\
    \ need = 0;\n        for (auto x : p)\n            need += x ? (x - 1) / m + 1\
    \ : 1;\n        if (need <= b)\n            hi = m;\n        else\n          \
    \  lo = m + 1;\n    }\n    return lo;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/HomogeneousDistrictBooths.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/HomogeneousDistrictBooths.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <optional>\n#include <span>\n\
    #include <stdexcept>\n\nnamespace eez::daily {\ninline std::optional<std::uint32_t>\
    \ homogeneous_district_booths(std::span<const std::uint32_t> p,\n            \
    \                                                    std::uint64_t b) {\n    if\
    \ (p.size() > 1000000)\n        throw std::length_error(\"districts\");\n    if\
    \ (p.empty()) {\n        if (b)\n            return std::nullopt;\n        return\
    \ 0;\n    }\n    if (b < p.size())\n        return std::nullopt;\n    auto hi\
    \ = *std::max_element(p.begin(), p.end());\n    unsigned lo = hi ? 1 : 0;\n  \
    \  while (lo < hi) {\n        auto m = lo + (hi - lo) / 2;\n        std::uint64_t\
    \ need = 0;\n        for (auto x : p)\n            need += x ? (x - 1) / m + 1\
    \ : 1;\n        if (need <= b)\n            hi = m;\n        else\n          \
    \  lo = m + 1;\n    }\n    return lo;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/HomogeneousDistrictBooths.hpp
  requiredBy:
  - tests/multiset_expansion_34.cpp
  - tests/multiset_expansion_34_samples.cpp
  timestamp: '2026-12-28 18:17:03+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/HomogeneousDistrictBooths.hpp
layout: document
title: "\u5404\u7FA4\u3092\u5C02\u7528\u67A0\u306B\u5206\u5272\u3057\u3001\u6700\u5927\
  \u306E\u67A0\u30B5\u30A4\u30BA\u3092\u6700\u5C0F\u5316"
---

各地域に最低一窓口を配る。窓口は一地域専用だが、同じ地域の人は複数の窓口に分けられる。 最大一窓口当たり人数の最小値を返す。窓口不足は解なし。

## API

`homogeneous_district_booths(population,booths)`。地域100万以下。地域が無い場合は窓口0の場合に限り0。

~~~cpp
#include "daily/algorithm/HomogeneousDistrictBooths.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{8,3};assert(homogeneous_district_booths(a,4)==3);
}
~~~

## 正当性と計算量

上限 $L$ に対する各地域の必要窓口は人口を $L$ で切り上げて割った値と1の大きい方。この合計を総窓口数以下にできるかは単調なので二分探索する。

時間 $O(N\log(V+2))$、空間 $O(1)$。$V$ は最大人口。
