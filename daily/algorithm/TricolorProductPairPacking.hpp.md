---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_38.cpp
    title: tests/multiset_expansion_38.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_38_samples.cpp
    title: tests/multiset_expansion_38_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TricolorProductPairPacking.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TricolorProductPairPacking.hpp
  bundledCode: "#line 2 \"daily/algorithm/TricolorProductPairPacking.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TricolorProductPairPacking.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstdint>\n#include <functional>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::uint64_t\
    \ tricolor_product_pair_packing(std::array<std::vector<std::uint32_t>, 3> a) {\n\
    \    using U = std::uint64_t;\n    for (auto &b : a) {\n        if (b.size() >\
    \ 200)\n            throw std::length_error(\"cubic DP\");\n        for (auto\
    \ v : b)\n            if (v > 1000000)\n                throw std::invalid_argument(\"\
    value\");\n        std::sort(b.begin(), b.end(), std::greater<>());\n    }\n \
    \   auto r = a[0].size(), g = a[1].size(), b = a[2].size();\n    std::vector<U>\
    \ d((r + 1) * (g + 1) * (b + 1));\n    auto at = [&](auto i, auto j, auto k) ->\
    \ U & { return d[(i * (g + 1) + j) * (b + 1) + k]; };\n    for (auto i = r + 1;\
    \ i--;)\n        for (auto j = g + 1; j--;)\n            for (auto k = b + 1;\
    \ k--;) {\n                auto &v = at(i, j, k);\n                if (i < r &&\
    \ j < g)\n                    v = std::max(v, U(a[0][i]) * a[1][j] + at(i + 1,\
    \ j + 1, k));\n                if (i < r && k < b)\n                    v = std::max(v,\
    \ U(a[0][i]) * a[2][k] + at(i + 1, j, k + 1));\n                if (j < g && k\
    \ < b)\n                    v = std::max(v, U(a[1][j]) * a[2][k] + at(i, j + 1,\
    \ k + 1));\n            }\n    return d[0];\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TricolorProductPairPacking.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TricolorProductPairPacking.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstdint>\n#include <functional>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::uint64_t\
    \ tricolor_product_pair_packing(std::array<std::vector<std::uint32_t>, 3> a) {\n\
    \    using U = std::uint64_t;\n    for (auto &b : a) {\n        if (b.size() >\
    \ 200)\n            throw std::length_error(\"cubic DP\");\n        for (auto\
    \ v : b)\n            if (v > 1000000)\n                throw std::invalid_argument(\"\
    value\");\n        std::sort(b.begin(), b.end(), std::greater<>());\n    }\n \
    \   auto r = a[0].size(), g = a[1].size(), b = a[2].size();\n    std::vector<U>\
    \ d((r + 1) * (g + 1) * (b + 1));\n    auto at = [&](auto i, auto j, auto k) ->\
    \ U & { return d[(i * (g + 1) + j) * (b + 1) + k]; };\n    for (auto i = r + 1;\
    \ i--;)\n        for (auto j = g + 1; j--;)\n            for (auto k = b + 1;\
    \ k--;) {\n                auto &v = at(i, j, k);\n                if (i < r &&\
    \ j < g)\n                    v = std::max(v, U(a[0][i]) * a[1][j] + at(i + 1,\
    \ j + 1, k));\n                if (i < r && k < b)\n                    v = std::max(v,\
    \ U(a[0][i]) * a[2][k] + at(i + 1, j, k + 1));\n                if (j < g && k\
    \ < b)\n                    v = std::max(v, U(a[1][j]) * a[2][k] + at(i, j + 1,\
    \ k + 1));\n            }\n    return d[0];\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TricolorProductPairPacking.hpp
  requiredBy:
  - tests/multiset_expansion_38.cpp
  - tests/multiset_expansion_38_samples.cpp
  timestamp: '2026-12-28 18:17:03+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TricolorProductPairPacking.hpp
layout: document
title: "\u4E09\u888B\u306E\u7570\u8272\u8981\u7D20\u3092\u4E8C\u500B\u305A\u3064\u7D44\
  \u307F\u3001\u7A4D\u306E\u7DCF\u548C\u3092\u6700\u5927\u5316\u3059\u308B"
---

三つの袋に非負の値が入っている。別の袋の品を一つずつ組ませると両者の積を得る。未使用品があってよい。 品を再利用せずに達成できる総得点の最大値を返す。

## API

`tricolor_product_pair_packing(bags)`。各袋200個以下、価値 $10^6$ 以下。

~~~cpp
#include "daily/algorithm/TricolorProductPairPacking.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::array<std::vector<std::uint32_t>,3>a; a[0]={3};a[1]={5};a[2]={4};assert(tricolor_product_pair_packing(a)==20);
}
~~~

## 正当性と計算量

各袋は降順にし、先頭から選ぶ三通りの組のいずれかでDPする。この正規形は交換で得られる：最大の未使用値 $x$ の相方が別袋の先頭 $y$ でなければ、$y$ と現在の相方を交換する。$y$ の元の相方は $x$ 以下なので積和が減らない。最大値が未使用なら同色の使用品と交換でき、同色が一つも使われないなら残る二袋だけを処理する。

時間・空間 $O((R+1)(G+1)(B+1))$。各袋が空の場合もある。
