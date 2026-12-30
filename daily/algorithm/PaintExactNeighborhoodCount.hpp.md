---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range_10.cpp
    title: tests/sequence_transforms/range_10.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PaintExactNeighborhoodCount.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PaintExactNeighborhoodCount.hpp
  bundledCode: "#line 2 \"daily/algorithm/PaintExactNeighborhoodCount.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/PaintExactNeighborhoodCount.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct NeighborhoodPaintPlan {\n    std::int64_t cost;\n\
    \    std::vector<int> colors;\n};\n// Unpainted entries (-1) choose one of C colors\
    \ at their own prices, locked entries stay free.\ninline std::optional<NeighborhoodPaintPlan>\n\
    paint_exact_neighborhood_count(std::span<const int> p, int colors, int groups,\n\
    \                               std::span<const int> price, std::size_t cells\
    \ = 8'000'000) {\n    if (colors <= 0 || groups < 0 || p.size() > std::size_t(std::numeric_limits<int>::max()))\n\
    \        return std::nullopt;\n    const int n = int(p.size());\n    if (groups\
    \ > n || (n && !groups))\n        return std::nullopt;\n    if (p.size() > std::numeric_limits<std::size_t>::max()\
    \ / std::size_t(colors) ||\n        price.size() != p.size() * std::size_t(colors))\n\
    \        return std::nullopt;\n    for (int v : p)\n        if (v < -1 || v >=\
    \ colors)\n            return std::nullopt;\n    for (int v : price)\n       \
    \ if (v < 0)\n            return std::nullopt;\n    if (!n)\n        return NeighborhoodPaintPlan{0,\
    \ {}};\n    const auto rows = std::size_t(groups) + 1;\n    if (rows > cells /\
    \ p.size() / std::size_t(colors))\n        throw std::length_error(\"paint DP\
    \ budget\");\n    const std::size_t w = rows * colors;\n    constexpr auto inf\
    \ = std::uint64_t(std::numeric_limits<std::int64_t>::max());\n    std::vector<std::uint64_t>\
    \ prev(w, inf), next(w);\n    std::vector<int> link(p.size() * w, -1);\n    auto\
    \ ix = [&](int g, int c) { return std::size_t(g) * colors + c; };\n    for (int\
    \ c = 0; c < colors; ++c)\n        if (p[0] == -1 || p[0] == c)\n            prev[ix(1,\
    \ c)] = p[0] < 0 ? std::uint64_t(price[c]) : 0;\n    for (int i = 1; i < n; ++i)\
    \ {\n        std::fill(next.begin(), next.end(), inf);\n        for (int g = 1;\
    \ g <= std::min(groups, i + 1); ++g) {\n            int a = -1, b = -1;\n    \
    \        for (int c = 0; c < colors; ++c) {\n                const auto s = prev[ix(g\
    \ - 1, c)];\n                if (s == inf)\n                    continue;\n  \
    \              if (a < 0 || s < prev[ix(g - 1, a)]) {\n                    b =\
    \ a;\n                    a = c;\n                } else if (b < 0 || s < prev[ix(g\
    \ - 1, b)])\n                    b = c;\n            }\n            for (int c\
    \ = 0; c < colors; ++c)\n                if (p[i] == -1 || p[i] == c) {\n    \
    \                auto s = prev[ix(g, c)];\n                    int from = c;\n\
    \                    const int other = a == c ? b : a;\n                    if\
    \ (other >= 0 && prev[ix(g - 1, other)] < s) {\n                        s = prev[ix(g\
    \ - 1, other)];\n                        from = other;\n                    }\n\
    \                    if (s == inf)\n                        continue;\n      \
    \              next[ix(g, c)] =\n                        s + (p[i] < 0 ? std::uint64_t(price[std::size_t(i)\
    \ * colors + c]) : 0);\n                    link[std::size_t(i) * w + ix(g, c)]\
    \ = from;\n                }\n        }\n        prev.swap(next);\n    }\n   \
    \ int best = 0;\n    for (int c = 1; c < colors; ++c)\n        if (prev[ix(groups,\
    \ c)] < prev[ix(groups, best)])\n            best = c;\n    if (prev[ix(groups,\
    \ best)] == inf)\n        return std::nullopt;\n    NeighborhoodPaintPlan out{std::int64_t(prev[ix(groups,\
    \ best)]), std::vector<int>(p.size())};\n    for (int i = n - 1, g = groups; i\
    \ >= 0; --i) {\n        out.colors[i] = best;\n        if (i) {\n            const\
    \ int old = link[std::size_t(i) * w + ix(g, best)];\n            g -= old != best;\n\
    \            best = old;\n        }\n    }\n    return out;\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PaintExactNeighborhoodCount.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PaintExactNeighborhoodCount.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct NeighborhoodPaintPlan {\n    std::int64_t cost;\n\
    \    std::vector<int> colors;\n};\n// Unpainted entries (-1) choose one of C colors\
    \ at their own prices, locked entries stay free.\ninline std::optional<NeighborhoodPaintPlan>\n\
    paint_exact_neighborhood_count(std::span<const int> p, int colors, int groups,\n\
    \                               std::span<const int> price, std::size_t cells\
    \ = 8'000'000) {\n    if (colors <= 0 || groups < 0 || p.size() > std::size_t(std::numeric_limits<int>::max()))\n\
    \        return std::nullopt;\n    const int n = int(p.size());\n    if (groups\
    \ > n || (n && !groups))\n        return std::nullopt;\n    if (p.size() > std::numeric_limits<std::size_t>::max()\
    \ / std::size_t(colors) ||\n        price.size() != p.size() * std::size_t(colors))\n\
    \        return std::nullopt;\n    for (int v : p)\n        if (v < -1 || v >=\
    \ colors)\n            return std::nullopt;\n    for (int v : price)\n       \
    \ if (v < 0)\n            return std::nullopt;\n    if (!n)\n        return NeighborhoodPaintPlan{0,\
    \ {}};\n    const auto rows = std::size_t(groups) + 1;\n    if (rows > cells /\
    \ p.size() / std::size_t(colors))\n        throw std::length_error(\"paint DP\
    \ budget\");\n    const std::size_t w = rows * colors;\n    constexpr auto inf\
    \ = std::uint64_t(std::numeric_limits<std::int64_t>::max());\n    std::vector<std::uint64_t>\
    \ prev(w, inf), next(w);\n    std::vector<int> link(p.size() * w, -1);\n    auto\
    \ ix = [&](int g, int c) { return std::size_t(g) * colors + c; };\n    for (int\
    \ c = 0; c < colors; ++c)\n        if (p[0] == -1 || p[0] == c)\n            prev[ix(1,\
    \ c)] = p[0] < 0 ? std::uint64_t(price[c]) : 0;\n    for (int i = 1; i < n; ++i)\
    \ {\n        std::fill(next.begin(), next.end(), inf);\n        for (int g = 1;\
    \ g <= std::min(groups, i + 1); ++g) {\n            int a = -1, b = -1;\n    \
    \        for (int c = 0; c < colors; ++c) {\n                const auto s = prev[ix(g\
    \ - 1, c)];\n                if (s == inf)\n                    continue;\n  \
    \              if (a < 0 || s < prev[ix(g - 1, a)]) {\n                    b =\
    \ a;\n                    a = c;\n                } else if (b < 0 || s < prev[ix(g\
    \ - 1, b)])\n                    b = c;\n            }\n            for (int c\
    \ = 0; c < colors; ++c)\n                if (p[i] == -1 || p[i] == c) {\n    \
    \                auto s = prev[ix(g, c)];\n                    int from = c;\n\
    \                    const int other = a == c ? b : a;\n                    if\
    \ (other >= 0 && prev[ix(g - 1, other)] < s) {\n                        s = prev[ix(g\
    \ - 1, other)];\n                        from = other;\n                    }\n\
    \                    if (s == inf)\n                        continue;\n      \
    \              next[ix(g, c)] =\n                        s + (p[i] < 0 ? std::uint64_t(price[std::size_t(i)\
    \ * colors + c]) : 0);\n                    link[std::size_t(i) * w + ix(g, c)]\
    \ = from;\n                }\n        }\n        prev.swap(next);\n    }\n   \
    \ int best = 0;\n    for (int c = 1; c < colors; ++c)\n        if (prev[ix(groups,\
    \ c)] < prev[ix(groups, best)])\n            best = c;\n    if (prev[ix(groups,\
    \ best)] == inf)\n        return std::nullopt;\n    NeighborhoodPaintPlan out{std::int64_t(prev[ix(groups,\
    \ best)]), std::vector<int>(p.size())};\n    for (int i = n - 1, g = groups; i\
    \ >= 0; --i) {\n        out.colors[i] = best;\n        if (i) {\n            const\
    \ int old = link[std::size_t(i) * w + ix(g, best)];\n            g -= old != best;\n\
    \            best = old;\n        }\n    }\n    return out;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PaintExactNeighborhoodCount.hpp
  requiredBy:
  - tests/sequence_transforms/range_10.cpp
  timestamp: '2026-12-25 02:42:58+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PaintExactNeighborhoodCount.hpp
layout: document
title: "\u65E2\u77E5\u306E\u8272\u3092\u4FDD\u3064\u6975\u5927\u540C\u5024\u533A\u9593\
  \u6570\u6307\u5B9A\u306E\u6700\u5C0F\u5F69\u8272\u8CBB\u7528"
---

固定された色と未着色点をもつ列で、未着色点の各色の価格が与えられる。着色後の極大単色区間数をちょうど G にする。 最小費用と全ての最終色。

## API

`eez::daily::paint_exact_neighborhood_count(p,colors,groups,price,cells)`

未着色は −1、色は 0,…,C−1。価格は N×C の行優先配列で非負。既着色点は無料で固定。不正・不能は std::nullopt、既定 800 万セル超過は std::length_error。

**計算量：** $O(NGC)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/PaintExactNeighborhoodCount.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{-1,1,-1},c{1,9,0,0,1,9};
    auto a=paint_exact_neighborhood_count(p,2,3,c);
    assert(a && a->cost==2 && (a->colors==std::vector<int>{0,1,0}));
}
~~~

## 成立する理由

左から色を決め、最後の色と区間数を状態にする。同色を続ければ区間数は変わらず、異なる色なら一つ増える。ある色以外で最も安い前駆は、区間数ごとに最安色と次点色を一つずつ持つだけで定数時間に得られる。
