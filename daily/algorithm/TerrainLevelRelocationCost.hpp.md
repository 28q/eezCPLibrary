---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_37.cpp
    title: tests/multiset_expansion_37.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_37_samples.cpp
    title: tests/multiset_expansion_37_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TerrainLevelRelocationCost.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TerrainLevelRelocationCost.hpp
  bundledCode: "#line 2 \"daily/algorithm/TerrainLevelRelocationCost.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TerrainLevelRelocationCost.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n\nnamespace eez::daily {\ninline std::pair<std::uint64_t,\
    \ std::uint32_t>\nterrain_level_relocation_cost(std::span<const std::uint32_t>\
    \ a, std::uint32_t buy, std::uint32_t drop,\n                              std::uint32_t\
    \ transfer) {\n    using U = std::uint64_t;\n    if (a.size() > 1000000)\n   \
    \     throw std::invalid_argument(\"size or costs\");\n    if (a.empty())\n  \
    \      return {0, 0};\n    auto lo = *std::min_element(a.begin(), a.end()), hi\
    \ = *std::max_element(a.begin(), a.end());\n    U volume = U(hi - lo) * a.size(),\
    \ bound = std::max(buy, drop);\n    if (bound && volume > std::numeric_limits<U>::max()\
    \ / bound)\n        throw std::overflow_error(\"cost bound\");\n    auto unit\
    \ = std::min<U>(transfer, U(buy) + drop);\n    auto cost = [&](auto h) {\n   \
    \     U d = 0, s = 0;\n        for (auto v : a) {\n            if (v < h)\n  \
    \              d += h - v;\n            else\n                s += v - h;\n  \
    \      }\n        auto t = std::min(d, s);\n        return t * unit + (d - t)\
    \ * buy + (s - t) * drop;\n    };\n    while (lo < hi) {\n        auto m = lo\
    \ + (hi - lo) / 2;\n        if (cost(m) <= cost(m + 1))\n            hi = m;\n\
    \        else\n            lo = m + 1;\n    }\n    return {cost(lo), lo};\n}\n\
    } // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TerrainLevelRelocationCost.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TerrainLevelRelocationCost.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n\nnamespace eez::daily {\ninline std::pair<std::uint64_t,\
    \ std::uint32_t>\nterrain_level_relocation_cost(std::span<const std::uint32_t>\
    \ a, std::uint32_t buy, std::uint32_t drop,\n                              std::uint32_t\
    \ transfer) {\n    using U = std::uint64_t;\n    if (a.size() > 1000000)\n   \
    \     throw std::invalid_argument(\"size or costs\");\n    if (a.empty())\n  \
    \      return {0, 0};\n    auto lo = *std::min_element(a.begin(), a.end()), hi\
    \ = *std::max_element(a.begin(), a.end());\n    U volume = U(hi - lo) * a.size(),\
    \ bound = std::max(buy, drop);\n    if (bound && volume > std::numeric_limits<U>::max()\
    \ / bound)\n        throw std::overflow_error(\"cost bound\");\n    auto unit\
    \ = std::min<U>(transfer, U(buy) + drop);\n    auto cost = [&](auto h) {\n   \
    \     U d = 0, s = 0;\n        for (auto v : a) {\n            if (v < h)\n  \
    \              d += h - v;\n            else\n                s += v - h;\n  \
    \      }\n        auto t = std::min(d, s);\n        return t * unit + (d - t)\
    \ * buy + (s - t) * drop;\n    };\n    while (lo < hi) {\n        auto m = lo\
    \ + (hi - lo) / 2;\n        if (cost(m) <= cost(m + 1))\n            hi = m;\n\
    \        else\n            lo = m + 1;\n    }\n    return {cost(lo), lo};\n}\n\
    } // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TerrainLevelRelocationCost.hpp
  requiredBy:
  - tests/multiset_expansion_37.cpp
  - tests/multiset_expansion_37_samples.cpp
  timestamp: '2026-12-28 18:17:03+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TerrainLevelRelocationCost.hpp
layout: document
title: "\u8FFD\u52A0\u30FB\u9664\u53BB\u30FB\u5217\u9593\u79FB\u52D5\u306B\u8CBB\u7528\
  \u304C\u3042\u308B\u67F1\u3092\u6700\u5C0F\u8CBB\u7528\u3067\u7B49\u9AD8\u5316\u3059\
  \u308B"
---

各柱の高さと、一単位の追加・除去・他の柱への移動の三つの費用が与えられる。 すべてを同じ高さにする最小費用と、それを達成する最小の高さを返す。

## API

`terrain_level_relocation_cost(heights,add,erase,move)`。$N\le10^6$、高さ・単価は非負32ビット。事前上界 $N(\max h-\min h)\max(A,R)$ が64ビットを超える場合は例外。高さは最小の初期高から最大の初期高の範囲で選ぶ。

~~~cpp
#include "daily/algorithm/TerrainLevelRelocationCost.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>x{0,4};auto z=terrain_level_relocation_cost(x,3,3,1);assert(z.first==2&&z.second==2);
}
~~~

## 正当性と計算量

目標高で不足を $D$、余剰を $S$ とする。移動単価は追加と除去の和との小さい方まででよく、$\min(D,S)$ 単位を移す。$D\le S$ の区間では費用は $R(S-D)+M D$、$S\le D$ では $A(D-S)+M S$。前者・後者とも凸で、平均高さでの傾きは $M\le A+R$ により減少しない。差分の符号を二分探索する。

時間 $O(N\log V)$、空間 $O(1)$。高さ範囲幅が定数なら $O(N)$。
