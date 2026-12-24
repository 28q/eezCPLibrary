---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range_09.cpp
    title: tests/sequence_transforms/range_09.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/EqualCyclicWindowSumEdits.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualCyclicWindowSumEdits.hpp
  bundledCode: "#line 2 \"daily/algorithm/EqualCyclicWindowSumEdits.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/EqualCyclicWindowSumEdits.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct EqualCyclicWindows {\n   \
    \ std::uint64_t unit_edits;\n    std::vector<int> result;\n};\n// Make sums of\
    \ all cyclic windows of the specified positive length equal using unit point edits.\n\
    inline std::optional<EqualCyclicWindows> equal_cyclic_window_sum_edits(std::span<const\
    \ int> p,\n                                                                  \
    \     std::size_t k) {\n    if (!k || k > p.size())\n        return std::nullopt;\n\
    \    if (p.size() > std::size_t(std::numeric_limits<int>::max()))\n        throw\
    \ std::length_error(\"cyclic length\");\n    const auto g = std::gcd(p.size(),\
    \ k);\n    EqualCyclicWindows out{0, {p.begin(), p.end()}};\n    std::vector<int>\
    \ values;\n    for (std::size_t r = 0; r < g; ++r) {\n        values.clear();\n\
    \        for (auto i = r; i < p.size(); i += g)\n            values.push_back(p[i]);\n\
    \        std::sort(values.begin(), values.end());\n        const int m = values[values.size()\
    \ / 2];\n        for (auto i = r; i < p.size(); i += g) {\n            out.result[i]\
    \ = m;\n            const auto d = std::int64_t(p[i]) - m;\n            out.unit_edits\
    \ += std::uint64_t(d < 0 ? -d : d);\n        }\n    }\n    return out;\n}\n} //\
    \ namespace eez::daily\n"
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualCyclicWindowSumEdits.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/EqualCyclicWindowSumEdits.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct EqualCyclicWindows {\n   \
    \ std::uint64_t unit_edits;\n    std::vector<int> result;\n};\n// Make sums of\
    \ all cyclic windows of the specified positive length equal using unit point edits.\n\
    inline std::optional<EqualCyclicWindows> equal_cyclic_window_sum_edits(std::span<const\
    \ int> p,\n                                                                  \
    \     std::size_t k) {\n    if (!k || k > p.size())\n        return std::nullopt;\n\
    \    if (p.size() > std::size_t(std::numeric_limits<int>::max()))\n        throw\
    \ std::length_error(\"cyclic length\");\n    const auto g = std::gcd(p.size(),\
    \ k);\n    EqualCyclicWindows out{0, {p.begin(), p.end()}};\n    std::vector<int>\
    \ values;\n    for (std::size_t r = 0; r < g; ++r) {\n        values.clear();\n\
    \        for (auto i = r; i < p.size(); i += g)\n            values.push_back(p[i]);\n\
    \        std::sort(values.begin(), values.end());\n        const int m = values[values.size()\
    \ / 2];\n        for (auto i = r; i < p.size(); i += g) {\n            out.result[i]\
    \ = m;\n            const auto d = std::int64_t(p[i]) - m;\n            out.unit_edits\
    \ += std::uint64_t(d < 0 ? -d : d);\n        }\n    }\n    return out;\n}\n} //\
    \ namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/EqualCyclicWindowSumEdits.hpp
  requiredBy:
  - tests/sequence_transforms/range_09.cpp
  timestamp: '2026-12-25 02:39:24+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/EqualCyclicWindowSumEdits.hpp
layout: document
title: "\u5168\u3066\u306E\u5186\u74B0\u7A93\u306E\u548C\u3092\u5358\u4F4D\u7DE8\u96C6\
  \u3067\u7B49\u3057\u304F\u3059\u308B"
---

円環列の一点を 1 増減し、長さ K の全ての円環窓の和が一致するようにする。 最小単位手数と完成列。

## API

`eez::daily::equal_cyclic_window_sum_edits(p,k)`

1≤K≤N。範囲外は std::nullopt。負の値を含む列にも対応。N≤INT_MAX。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/EqualCyclicWindowSumEdits.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{1,4,1,3};
    auto a=equal_cyclic_window_sum_edits(p,2);
    assert(a && a->unit_edits==1);
}
~~~

## 成立する理由

隣り合う窓和の差が 0 である条件は、入る点と出る点の値が等しいこと。その全体は添字の差 K をたどった閉路ごとの等値条件、つまり $\gcd(N,K)$ 個の剰余類となる。各群の絶対差和を最小にする中央値に全点を動かせばよい。
