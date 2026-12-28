---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_30.cpp
    title: tests/multiset_expansion_30.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_30_samples.cpp
    title: tests/multiset_expansion_30_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeVendorCompatibilityPackage.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeVendorCompatibilityPackage.hpp
  bundledCode: "#line 2 \"daily/algorithm/ThreeVendorCompatibilityPackage.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeVendorCompatibilityPackage.hpp.html\n\
    #include <array>\n#include <cstddef>\n#include <cstdint>\n#include <optional>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct ThreeVendorPackage\
    \ {\n    std::array<std::size_t, 3> companies;\n    std::uint64_t price;\n};\n\
    inline std::optional<ThreeVendorPackage>\nthree_vendor_compatibility_package(const\
    \ std::array<std::vector<std::uint32_t>, 3> &prices,\n                       \
    \            const std::array<std::vector<std::vector<std::uint8_t>>, 3> &allowed)\
    \ {\n    for (unsigned t = 0; t < 3; ++t) {\n        if (allowed[t].size() !=\
    \ prices[t].size())\n            throw std::invalid_argument(\"compatibility rows\"\
    );\n        for (const auto &r : allowed[t]) {\n            if (r.size() != prices[(t\
    \ + 1) % 3].size())\n                throw std::invalid_argument(\"compatibility\
    \ columns\");\n            for (auto x : r)\n                if (x > 1)\n    \
    \                throw std::invalid_argument(\"nonbinary compatibility\");\n \
    \       }\n    }\n    std::optional<ThreeVendorPackage> best;\n    for (std::size_t\
    \ i = 0; i < prices[0].size(); ++i)\n        for (std::size_t j = 0; j < prices[1].size();\
    \ ++j)\n            if (allowed[0][i][j])\n                for (std::size_t k\
    \ = 0; k < prices[2].size(); ++k)\n                    if (allowed[1][j][k] &&\
    \ allowed[2][k][i]) {\n                        auto v = std::uint64_t(prices[0][i])\
    \ + prices[1][j] + prices[2][k];\n                        if (!best || v < best->price)\n\
    \                            best = ThreeVendorPackage{{i, j, k}, v};\n      \
    \              }\n    return best;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeVendorCompatibilityPackage.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeVendorCompatibilityPackage.hpp.html\n\
    #include <array>\n#include <cstddef>\n#include <cstdint>\n#include <optional>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct ThreeVendorPackage\
    \ {\n    std::array<std::size_t, 3> companies;\n    std::uint64_t price;\n};\n\
    inline std::optional<ThreeVendorPackage>\nthree_vendor_compatibility_package(const\
    \ std::array<std::vector<std::uint32_t>, 3> &prices,\n                       \
    \            const std::array<std::vector<std::vector<std::uint8_t>>, 3> &allowed)\
    \ {\n    for (unsigned t = 0; t < 3; ++t) {\n        if (allowed[t].size() !=\
    \ prices[t].size())\n            throw std::invalid_argument(\"compatibility rows\"\
    );\n        for (const auto &r : allowed[t]) {\n            if (r.size() != prices[(t\
    \ + 1) % 3].size())\n                throw std::invalid_argument(\"compatibility\
    \ columns\");\n            for (auto x : r)\n                if (x > 1)\n    \
    \                throw std::invalid_argument(\"nonbinary compatibility\");\n \
    \       }\n    }\n    std::optional<ThreeVendorPackage> best;\n    for (std::size_t\
    \ i = 0; i < prices[0].size(); ++i)\n        for (std::size_t j = 0; j < prices[1].size();\
    \ ++j)\n            if (allowed[0][i][j])\n                for (std::size_t k\
    \ = 0; k < prices[2].size(); ++k)\n                    if (allowed[1][j][k] &&\
    \ allowed[2][k][i]) {\n                        auto v = std::uint64_t(prices[0][i])\
    \ + prices[1][j] + prices[2][k];\n                        if (!best || v < best->price)\n\
    \                            best = ThreeVendorPackage{{i, j, k}, v};\n      \
    \              }\n    return best;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ThreeVendorCompatibilityPackage.hpp
  requiredBy:
  - tests/multiset_expansion_30_samples.cpp
  - tests/multiset_expansion_30.cpp
  timestamp: '2026-12-28 17:11:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ThreeVendorCompatibilityPackage.hpp
layout: document
title: "\u4E09\u90E8\u9580\u304B\u3089\u4E00\u793E\u305A\u3064\u3001\u4E09\u3064\u306E\
  \u76F8\u4E92\u63D0\u643A\u6761\u4EF6\u3092\u6E80\u305F\u3059\u6700\u5B89\u306E\u7D44\
  \u3092\u9078\u3076"
---

三部門の各業者には料金がある。第一・第二、第二・第三、第三・第一の組ごとに提携可否表が与えられる。 全三対が提携する組で料金合計最小の三社を返す。ないときは解なし、同額なら添字辞書順。

## API

`three_vendor_compatibility_package(prices,allowed)`。各配列の要素は3部門。allowed[t][i][j]は部門tから次の部門への0/1。

~~~cpp
#include "daily/algorithm/ThreeVendorCompatibilityPackage.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::array<std::vector<std::uint32_t>,3> p;for(auto& row:p)row={4};std::array<std::vector<std::vector<std::uint8_t>>,3> c;for(auto& t:c)t={ {1} };assert(three_vendor_compatibility_package(p,c)->price==12);
}
~~~

## 正当性と計算量

三社の選択が実現可能であることと、巡回的な三つの表が全て可であることは同値。添字辞書順に全候補を調べて、料金が厳密に下がる候補だけに更新する。

部門人数 $A,B,C$ に対し時間 $O(A+B+C+AB+BC+CA+ABC)$、追加空間 $O(1)$。
