---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_31.cpp
    title: tests/multiset_expansion_31.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_31_samples.cpp
    title: tests/multiset_expansion_31_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/GeometricThematicContests.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GeometricThematicContests.hpp
  bundledCode: "#line 2 \"daily/algorithm/GeometricThematicContests.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/GeometricThematicContests.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <numeric>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct ThematicContestPlan {\n    std::uint64_t total;\n\
    \    std::vector<std::pair<std::size_t, std::uint32_t>> days;\n};\ninline ThematicContestPlan\
    \ geometric_thematic_contests(std::span<const std::uint32_t> stock,\n        \
    \                                               std::uint32_t g = 2) {\n    using\
    \ U = std::uint64_t;\n    if (g < 2)\n        throw std::invalid_argument(\"growth\
    \ factor\");\n    std::vector<std::size_t> p(stock.size());\n    std::iota(p.begin(),\
    \ p.end(), std::size_t{});\n    std::sort(p.begin(), p.end(), [&](auto i, auto\
    \ j) { return stock[i] < stock[j]; });\n    ThematicContestPlan out{0, {}};\n\
    \    if (p.empty())\n        return out;\n    U max = stock[p.back()], last =\
    \ 1;\n    for (std::size_t l = 1; l <= p.size() && last <= max; ++l) {\n     \
    \   U first = max, factor = 1, sum = 0;\n        for (std::size_t j = 0; j < l;\
    \ ++j) {\n            first = std::min<U>(first, stock[p[p.size() - l + j]] /\
    \ factor);\n            sum += factor;\n            if (j + 1 < l)\n         \
    \       factor *= g;\n        }\n        if (first * sum > out.total) {\n    \
    \        out.total = first * sum;\n            out.days.clear();\n           \
    \ auto value = first;\n            for (std::size_t j = 0; j < l; ++j) {\n   \
    \             out.days.emplace_back(p[p.size() - l + j], static_cast<std::uint32_t>(value));\n\
    \                if (j + 1 < l)\n                    value *= g;\n           \
    \ }\n        }\n        if (last > max / g)\n            break;\n        last\
    \ *= g;\n    }\n    return out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GeometricThematicContests.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/GeometricThematicContests.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <numeric>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct ThematicContestPlan {\n    std::uint64_t total;\n\
    \    std::vector<std::pair<std::size_t, std::uint32_t>> days;\n};\ninline ThematicContestPlan\
    \ geometric_thematic_contests(std::span<const std::uint32_t> stock,\n        \
    \                                               std::uint32_t g = 2) {\n    using\
    \ U = std::uint64_t;\n    if (g < 2)\n        throw std::invalid_argument(\"growth\
    \ factor\");\n    std::vector<std::size_t> p(stock.size());\n    std::iota(p.begin(),\
    \ p.end(), std::size_t{});\n    std::sort(p.begin(), p.end(), [&](auto i, auto\
    \ j) { return stock[i] < stock[j]; });\n    ThematicContestPlan out{0, {}};\n\
    \    if (p.empty())\n        return out;\n    U max = stock[p.back()], last =\
    \ 1;\n    for (std::size_t l = 1; l <= p.size() && last <= max; ++l) {\n     \
    \   U first = max, factor = 1, sum = 0;\n        for (std::size_t j = 0; j < l;\
    \ ++j) {\n            first = std::min<U>(first, stock[p[p.size() - l + j]] /\
    \ factor);\n            sum += factor;\n            if (j + 1 < l)\n         \
    \       factor *= g;\n        }\n        if (first * sum > out.total) {\n    \
    \        out.total = first * sum;\n            out.days.clear();\n           \
    \ auto value = first;\n            for (std::size_t j = 0; j < l; ++j) {\n   \
    \             out.days.emplace_back(p[p.size() - l + j], static_cast<std::uint32_t>(value));\n\
    \                if (j + 1 < l)\n                    value *= g;\n           \
    \ }\n        }\n        if (last > max / g)\n            break;\n        last\
    \ *= g;\n    }\n    return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/GeometricThematicContests.hpp
  requiredBy:
  - tests/multiset_expansion_31_samples.cpp
  - tests/multiset_expansion_31.cpp
  timestamp: '2026-12-28 17:11:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/GeometricThematicContests.hpp
layout: document
title: "\u5225\u3005\u306E\u5206\u91CE\u3092\u4F7F\u3044\u3001\u4E00\u5B9A\u500D\u7387\
  \u3067\u5897\u3048\u308B\u65E5\u5225\u51FA\u984C\u6570\u306E\u7DCF\u548C\u3092\u6700\
  \u5927\u5316\u3059\u308B"
---

各分野の問題在庫が与えられる。各開催日は一つの異なる分野だけを使い、翌日の出題数は前日の正確に $g$ 倍。初日の問題数と日数を選べる。 使える最多問題数と、日順の分野・使用個数を返す。

## API

`geometric_thematic_contests(stock,g=2)`。個数は非負32ビット、$g\ge2$。使える分野がなければ空。

~~~cpp
#include "daily/algorithm/GeometricThematicContests.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{3,9,3,1};auto z=geometric_thematic_contests(a);assert(z.total==9);
}
~~~

## 正当性と計算量

日数 $L$ を固定すると、容量が大きい上位 $L$ 分野を小さい方から割り当てればよい。容量 $c_j$ が $xg^j$ 以上である必要十分条件から、最大初日個数は $\min_j\lfloor c_j/g^j\rfloor$。正の解を持つ日数だけ比較して証人を組む。

種類数 $C$、最大在庫 $F$ として時間 $O(C\log C+\log^2(F+2))$、空間 $O(C)$。
