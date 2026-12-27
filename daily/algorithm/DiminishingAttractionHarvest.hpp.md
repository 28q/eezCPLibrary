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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DiminishingAttractionHarvest.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DiminishingAttractionHarvest.hpp
  bundledCode: "#line 2 \"daily/algorithm/DiminishingAttractionHarvest.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DiminishingAttractionHarvest.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <numeric>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct DiminishingHarvest {\n    std::uint64_t reward;\n    std::vector<std::uint32_t>\
    \ uses;\n};\ninline DiminishingHarvest diminishing_attraction_harvest(std::span<const\
    \ std::uint32_t> v, std::uint64_t k) {\n    using U = std::uint64_t;\n    if (v.size()\
    \ > 1000000)\n        throw std::length_error(\"attraction count\");\n    U total\
    \ = std::accumulate(v.begin(), v.end(), U(0));\n    k = std::min(k, total);\n\
    \    U l = 0, r = v.empty() ? 0 : *std::max_element(v.begin(), v.end());\n   \
    \ auto greater = [&](U x) {\n        U n = 0;\n        for (auto q : v)\n    \
    \        if (q > x)\n                n += q - x;\n        return n;\n    };\n\
    \    while (l < r) {\n        U m = (l + r) / 2;\n        if (greater(m) <= k)\n\
    \            r = m;\n        else\n            l = m + 1;\n    }\n    U at = l,\
    \ left = k - greater(at);\n    DiminishingHarvest z{0, {}};\n    for (U q : v)\
    \ {\n        U n = q > at ? q - at : 0;\n        if (left && q >= at) {\n    \
    \        ++n;\n            --left;\n        }\n        z.uses.push_back(static_cast<std::uint32_t>(n));\n\
    \        U b = 2 * q - n + 1, a = n;\n        if (a % 2)\n            b /= 2;\n\
    \        else\n            a /= 2;\n        U add = a * b;\n        if (add >\
    \ std::numeric_limits<U>::max() - z.reward)\n            throw std::overflow_error(\"\
    diminishing reward\");\n        z.reward += add;\n    }\n    return z;\n}\n} //\
    \ namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DiminishingAttractionHarvest.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DiminishingAttractionHarvest.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <numeric>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct DiminishingHarvest {\n    std::uint64_t reward;\n    std::vector<std::uint32_t>\
    \ uses;\n};\ninline DiminishingHarvest diminishing_attraction_harvest(std::span<const\
    \ std::uint32_t> v, std::uint64_t k) {\n    using U = std::uint64_t;\n    if (v.size()\
    \ > 1000000)\n        throw std::length_error(\"attraction count\");\n    U total\
    \ = std::accumulate(v.begin(), v.end(), U(0));\n    k = std::min(k, total);\n\
    \    U l = 0, r = v.empty() ? 0 : *std::max_element(v.begin(), v.end());\n   \
    \ auto greater = [&](U x) {\n        U n = 0;\n        for (auto q : v)\n    \
    \        if (q > x)\n                n += q - x;\n        return n;\n    };\n\
    \    while (l < r) {\n        U m = (l + r) / 2;\n        if (greater(m) <= k)\n\
    \            r = m;\n        else\n            l = m + 1;\n    }\n    U at = l,\
    \ left = k - greater(at);\n    DiminishingHarvest z{0, {}};\n    for (U q : v)\
    \ {\n        U n = q > at ? q - at : 0;\n        if (left && q >= at) {\n    \
    \        ++n;\n            --left;\n        }\n        z.uses.push_back(static_cast<std::uint32_t>(n));\n\
    \        U b = 2 * q - n + 1, a = n;\n        if (a % 2)\n            b /= 2;\n\
    \        else\n            a /= 2;\n        U add = a * b;\n        if (add >\
    \ std::numeric_limits<U>::max() - z.reward)\n            throw std::overflow_error(\"\
    diminishing reward\");\n        z.reward += add;\n    }\n    return z;\n}\n} //\
    \ namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DiminishingAttractionHarvest.hpp
  requiredBy:
  - tests/multiset_expansion_21.cpp
  - tests/multiset_expansion_21_samples.cpp
  timestamp: '2026-12-27 18:11:16+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DiminishingAttractionHarvest.hpp
layout: document
title: "\u9078\u3093\u3060\u5728\u5EAB\u306E\u4FA1\u5024\u304C\u4E00\u3064\u6E1B\u308B\
  \u624B\u3092\u4E88\u7B97\u56DE\u6570\u3060\u3051\u884C\u3044\u6700\u5927\u8A55\u4FA1\
  \u3092\u5F97\u308B"
---

各種類の現在価値は非負整数。一手で任意の正価値の種類を選び、現在価値を得てその種類の価値を1減らす。手数は高々 $K$ とする。 最大獲得額と、元の各種類に使った手数を返す。

## API

`diminishing_attraction_harvest(values,k)`。32ビット非負価値、件数100万以下。最大獲得額が64ビットに収まらなければ例外。

~~~cpp
#include "daily/algorithm/DiminishingAttractionHarvest.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{4,2}; auto z=diminishing_attraction_harvest(a,4); assert(z.reward==11 && z.uses[0]==3);
}
~~~

## 正当性と計算量

種類 $i$ は値 $a_i,a_i-1,\ldots,1$ の列を提供し、この和集合の上位 $K$ 件は各列の接頭辞になる。閾値を二分探索し、その厳密上の値を等差数列の和で取り、閾値と同額の残数を配る。個々の手を列挙しない。

最大価値 $V$ に対し時間 $O(N\log(V+2))$、空間 $O(N)$。
