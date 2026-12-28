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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeColorSquaredDispersion.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeColorSquaredDispersion.hpp
  bundledCode: "#line 2 \"daily/algorithm/ThreeColorSquaredDispersion.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeColorSquaredDispersion.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct ColorDispersionPlan {\n  \
    \  std::uint64_t score;\n    std::array<std::size_t, 3> chosen;\n};\ninline std::optional<ColorDispersionPlan>\n\
    three_color_squared_dispersion(const std::array<std::vector<std::int32_t>, 3>\
    \ &groups) {\n    using T = std::pair<std::int32_t, std::size_t>;\n    std::array<std::vector<T>,\
    \ 3> p;\n    for (unsigned c = 0; c < 3; ++c) {\n        for (std::size_t i =\
    \ 0; i < groups[c].size(); ++i) {\n            auto x = groups[c][i];\n      \
    \      if (x < -1000000000 || x > 1000000000)\n                throw std::out_of_range(\"\
    gem value\");\n            p[c].emplace_back(x, i);\n        }\n        std::sort(p[c].begin(),\
    \ p[c].end());\n    }\n    std::array<unsigned, 3> perm{0, 1, 2};\n    std::optional<ColorDispersionPlan>\
    \ best;\n    auto sq = [](std::int64_t x) { return std::uint64_t(x * x); };\n\
    \    do {\n        auto [a, b, c] = perm;\n        for (auto [x, j] : p[b]) {\n\
    \            auto il = std::upper_bound(p[a].begin(), p[a].end(),\n          \
    \                             T{x, std::numeric_limits<std::size_t>::max()}),\n\
    \                 ir = std::lower_bound(p[c].begin(), p[c].end(), T{x, 0});\n\
    \            if (il == p[a].begin() || ir == p[c].end())\n                continue;\n\
    \            --il;\n            auto l = std::int64_t(il->first), r = std::int64_t(ir->first);\n\
    \            auto s = sq(l - x) + sq(x - r) + sq(l - r);\n            if (!best\
    \ || s < best->score) {\n                std::array<std::size_t, 3> ids{};\n \
    \               ids[a] = il->second;\n                ids[b] = j;\n          \
    \      ids[c] = ir->second;\n                best = ColorDispersionPlan{s, ids};\n\
    \            }\n        }\n    } while (std::next_permutation(perm.begin(), perm.end()));\n\
    \    return best;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeColorSquaredDispersion.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeColorSquaredDispersion.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct ColorDispersionPlan {\n  \
    \  std::uint64_t score;\n    std::array<std::size_t, 3> chosen;\n};\ninline std::optional<ColorDispersionPlan>\n\
    three_color_squared_dispersion(const std::array<std::vector<std::int32_t>, 3>\
    \ &groups) {\n    using T = std::pair<std::int32_t, std::size_t>;\n    std::array<std::vector<T>,\
    \ 3> p;\n    for (unsigned c = 0; c < 3; ++c) {\n        for (std::size_t i =\
    \ 0; i < groups[c].size(); ++i) {\n            auto x = groups[c][i];\n      \
    \      if (x < -1000000000 || x > 1000000000)\n                throw std::out_of_range(\"\
    gem value\");\n            p[c].emplace_back(x, i);\n        }\n        std::sort(p[c].begin(),\
    \ p[c].end());\n    }\n    std::array<unsigned, 3> perm{0, 1, 2};\n    std::optional<ColorDispersionPlan>\
    \ best;\n    auto sq = [](std::int64_t x) { return std::uint64_t(x * x); };\n\
    \    do {\n        auto [a, b, c] = perm;\n        for (auto [x, j] : p[b]) {\n\
    \            auto il = std::upper_bound(p[a].begin(), p[a].end(),\n          \
    \                             T{x, std::numeric_limits<std::size_t>::max()}),\n\
    \                 ir = std::lower_bound(p[c].begin(), p[c].end(), T{x, 0});\n\
    \            if (il == p[a].begin() || ir == p[c].end())\n                continue;\n\
    \            --il;\n            auto l = std::int64_t(il->first), r = std::int64_t(ir->first);\n\
    \            auto s = sq(l - x) + sq(x - r) + sq(l - r);\n            if (!best\
    \ || s < best->score) {\n                std::array<std::size_t, 3> ids{};\n \
    \               ids[a] = il->second;\n                ids[b] = j;\n          \
    \      ids[c] = ir->second;\n                best = ColorDispersionPlan{s, ids};\n\
    \            }\n        }\n    } while (std::next_permutation(perm.begin(), perm.end()));\n\
    \    return best;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ThreeColorSquaredDispersion.hpp
  requiredBy:
  - tests/multiset_expansion_31_samples.cpp
  - tests/multiset_expansion_31.cpp
  timestamp: '2026-12-28 17:11:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ThreeColorSquaredDispersion.hpp
layout: document
title: "\u4E09\u8272\u304B\u3089\u4E00\u500B\u305A\u3064\u9078\u3073\u3001\u4E09\u5BFE\
  \u306E\u5DEE\u306E\u4E8C\u4E57\u306E\u7DCF\u548C\u3092\u6700\u5C0F\u5316\u3059\u308B"
---

値を持つ品が三色に分かれている。各色から一個ずつ選んだ値を $x,y,z$ とする。 $(x-y)^2+(y-z)^2+(z-x)^2$ の最小値と選んだ品の三添字を返す。空の色があれば解なし。

## API

`three_color_squared_dispersion(groups)`。各値は絶対値10億以下。

~~~cpp
#include "daily/algorithm/ThreeColorSquaredDispersion.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::array<std::vector<std::int32_t>,3>g;g[0]={1};g[1]={2};g[2]={4};assert(three_color_squared_dispersion(g)->score==14);
}
~~~

## 正当性と計算量

どの色が最小・中央・最大かを全6通り試す。中央の値を固定すると、左右を中央に近づけることで三つの差はどれも増えない。従って他色の直前・直後の値を二分探索するだけでよい。

総品数 $N$ に対し時間 $O(N\log N)$、空間 $O(N)$。
