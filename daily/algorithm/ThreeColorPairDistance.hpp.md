---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_21.cpp
    title: tests/multiset_expansion_21.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_21_samples.cpp
    title: tests/multiset_expansion_21_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeColorPairDistance.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeColorPairDistance.hpp
  bundledCode: "#line 2 \"daily/algorithm/ThreeColorPairDistance.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeColorPairDistance.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\ninline std::uint64_t three_color_pair_distance(std::span<const\
    \ std::pair<unsigned, std::int64_t>> a) {\n    if (a.size() % 2)\n        throw\
    \ std::invalid_argument(\"even item count\");\n    std::array<std::vector<std::int64_t>,\
    \ 3> v;\n    for (auto [c, x] : a) {\n        if (c >= 3)\n            throw std::out_of_range(\"\
    color\");\n        v[c].push_back(x);\n    }\n    std::array<unsigned, 2> odd{};\n\
    \    unsigned n = 0;\n    for (unsigned c = 0; c < 3; ++c) {\n        std::sort(v[c].begin(),\
    \ v[c].end());\n        if (v[c].size() % 2)\n            odd[n++] = c;\n    }\n\
    \    if (!n)\n        return 0;\n    using U = std::uint64_t;\n    auto dist =\
    \ [&](unsigned c, unsigned d) {\n        U best = std::numeric_limits<U>::max();\n\
    \        std::size_t i = 0, j = 0;\n        while (i < v[c].size() && j < v[d].size())\
    \ {\n            std::int64_t x = v[c][i], y = v[d][j];\n            best = std::min(best,\
    \ (x >= y ? U(x) - U(y) : U(y) - U(x)));\n            if (x < y)\n           \
    \     ++i;\n            else\n                ++j;\n        }\n        return\
    \ best;\n    };\n    auto x = odd[0], y = odd[1], z = 3 - x - y;\n    auto direct\
    \ = dist(x, y), left = dist(x, z), right = dist(y, z);\n    return left >= direct\
    \ || right >= direct - left ? direct : left + right;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeColorPairDistance.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeColorPairDistance.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\ninline std::uint64_t three_color_pair_distance(std::span<const\
    \ std::pair<unsigned, std::int64_t>> a) {\n    if (a.size() % 2)\n        throw\
    \ std::invalid_argument(\"even item count\");\n    std::array<std::vector<std::int64_t>,\
    \ 3> v;\n    for (auto [c, x] : a) {\n        if (c >= 3)\n            throw std::out_of_range(\"\
    color\");\n        v[c].push_back(x);\n    }\n    std::array<unsigned, 2> odd{};\n\
    \    unsigned n = 0;\n    for (unsigned c = 0; c < 3; ++c) {\n        std::sort(v[c].begin(),\
    \ v[c].end());\n        if (v[c].size() % 2)\n            odd[n++] = c;\n    }\n\
    \    if (!n)\n        return 0;\n    using U = std::uint64_t;\n    auto dist =\
    \ [&](unsigned c, unsigned d) {\n        U best = std::numeric_limits<U>::max();\n\
    \        std::size_t i = 0, j = 0;\n        while (i < v[c].size() && j < v[d].size())\
    \ {\n            std::int64_t x = v[c][i], y = v[d][j];\n            best = std::min(best,\
    \ (x >= y ? U(x) - U(y) : U(y) - U(x)));\n            if (x < y)\n           \
    \     ++i;\n            else\n                ++j;\n        }\n        return\
    \ best;\n    };\n    auto x = odd[0], y = odd[1], z = 3 - x - y;\n    auto direct\
    \ = dist(x, y), left = dist(x, z), right = dist(y, z);\n    return left >= direct\
    \ || right >= direct - left ? direct : left + right;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ThreeColorPairDistance.hpp
  requiredBy:
  - tests/multiset_expansion_21.cpp
  - tests/multiset_expansion_21_samples.cpp
  timestamp: '2026-12-27 18:11:16+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ThreeColorPairDistance.hpp
layout: document
title: "\u540C\u8272\u30DA\u30A2\u306F\u7121\u6599\u3001\u7570\u8272\u30DA\u30A2\u306F\
  \u5024\u306E\u5DEE\u3092\u6255\u3046\u3068\u304D\u306E\u5168\u54E1\u306E\u30DA\u30A2\
  \u5206\u3051\u3092\u6700\u5C0F\u8CBB\u7528\u306B\u3059\u308B"
---

偶数個の品に三色のいずれかと数値が付く。全品を二個組にし、同色なら費用0、異色なら値の絶対差を払う。 全ペアの最小合計費用を返す。

## API

`three_color_pair_distance(items)`。各要素は色番号0..2と符号付き64ビット値。空列の費用は0。

~~~cpp
#include "daily/algorithm/ThreeColorPairDistance.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<unsigned,std::int64_t>> a{ {0,1},{1,10},{2,2},{2,9} }; assert(three_color_pair_distance(a)==2);
}
~~~

## 正当性と計算量

奇数個の色は0または2色。後者をA,B、残りをCとする。AB辺を使うなら最小AB差にでき、残りは同色。使わないならAC辺とBC辺を少なくとも一つずつ必要とする。両最小辺が別のC要素なら同時に使える。同一なら三角不等式よりそのA,Bを直接組にした方が高くない。各二色の最小距離はソート列の二本ポインタで計算する。

時間 $O(N\log N)$、空間 $O(N)$。
