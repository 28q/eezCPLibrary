---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_offline_toolkit.cpp
    title: tests/daily_offline_toolkit.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/optimization/MaskSetCover.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/MaskSetCover.hpp
  bundledCode: "#line 2 \"daily/optimization/MaskSetCover.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/optimization/MaskSetCover.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct CoverSet { std::uint32_t mask; long long cost; };\nstruct MaskSetCoverResult\
    \ { long long cost; std::vector<std::size_t> indices; };\n\n// Minimize cost over\
    \ subsets of the given sets, each used at most once.\ninline std::optional<MaskSetCoverResult>\
    \ mask_set_cover(int elements, const std::vector<CoverSet>& sets) {\n    if (elements\
    \ < 0 || elements > 22 || elements >= std::numeric_limits<std::size_t>::digits)\n\
    \        throw std::invalid_argument(\"mask set cover universe\");\n    const\
    \ auto full = (std::size_t{1} << elements) - 1;\n    std::vector<std::optional<long\
    \ long>> dp(full + 1);\n    std::vector<std::vector<bool>> take;\n    take.reserve(sets.size());\n\
    \    dp[0] = 0;\n    for (auto [set, cost] : sets) {\n        if (set > full)\
    \ throw std::invalid_argument(\"mask set cover set\");\n        auto& row = take.emplace_back(full\
    \ + 1);\n        for (std::size_t m = full + 1; m-- > 0;) {\n            auto\
    \ prev = dp[m & ~std::size_t(set)];\n            if (!prev) continue;\n      \
    \      auto cand = *prev + cost;\n            if (!dp[m] || cand < *dp[m]) {\n\
    \                dp[m] = cand;\n                row[m] = true;\n            }\n\
    \        }\n    }\n    if (!dp[full]) return std::nullopt;\n    MaskSetCoverResult\
    \ res{*dp[full], {}};\n    std::size_t remain = full;\n    for (auto i = sets.size();\
    \ i-- > 0;)\n        if (take[i][remain]) {\n            res.indices.push_back(i);\n\
    \            remain &= ~std::size_t(sets[i].mask);\n        }\n    std::reverse(res.indices.begin(),\
    \ res.indices.end());\n    return res;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/MaskSetCover.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/optimization/MaskSetCover.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct CoverSet { std::uint32_t mask; long long cost; };\nstruct MaskSetCoverResult\
    \ { long long cost; std::vector<std::size_t> indices; };\n\n// Minimize cost over\
    \ subsets of the given sets, each used at most once.\ninline std::optional<MaskSetCoverResult>\
    \ mask_set_cover(int elements, const std::vector<CoverSet>& sets) {\n    if (elements\
    \ < 0 || elements > 22 || elements >= std::numeric_limits<std::size_t>::digits)\n\
    \        throw std::invalid_argument(\"mask set cover universe\");\n    const\
    \ auto full = (std::size_t{1} << elements) - 1;\n    std::vector<std::optional<long\
    \ long>> dp(full + 1);\n    std::vector<std::vector<bool>> take;\n    take.reserve(sets.size());\n\
    \    dp[0] = 0;\n    for (auto [set, cost] : sets) {\n        if (set > full)\
    \ throw std::invalid_argument(\"mask set cover set\");\n        auto& row = take.emplace_back(full\
    \ + 1);\n        for (std::size_t m = full + 1; m-- > 0;) {\n            auto\
    \ prev = dp[m & ~std::size_t(set)];\n            if (!prev) continue;\n      \
    \      auto cand = *prev + cost;\n            if (!dp[m] || cand < *dp[m]) {\n\
    \                dp[m] = cand;\n                row[m] = true;\n            }\n\
    \        }\n    }\n    if (!dp[full]) return std::nullopt;\n    MaskSetCoverResult\
    \ res{*dp[full], {}};\n    std::size_t remain = full;\n    for (auto i = sets.size();\
    \ i-- > 0;)\n        if (take[i][remain]) {\n            res.indices.push_back(i);\n\
    \            remain &= ~std::size_t(sets[i].mask);\n        }\n    std::reverse(res.indices.begin(),\
    \ res.indices.end());\n    return res;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/optimization/MaskSetCover.hpp
  requiredBy:
  - tests/daily_offline_toolkit.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/optimization/MaskSetCover.hpp
layout: document
title: "\u5C0F\u3055\u306A\u5168\u4F53\u96C6\u5408\u306E\u6700\u5C0F\u8CBB\u7528\u88AB\
  \u8986"
---

## 問題

各部分集合と費用に対して、すべての要素を被覆する最小費用と、選んだ部分集合の番号を求める。

## API

- `mask_set_cover(elements, sets)`：各部分集合は `{mask,cost}`。各集合は高々1回採用する。
- 結果は最小費用 `cost` と、昇順の 0-indexed 集合番号列 `indices`。全体を被覆できなければ `std::nullopt`。
- 負の費用にも対応する。既に被覆済みの要素のみを含む集合でも、採用した方が費用が下がる場合がある。$N=0$ でも負費用の空集合を採用する。

## 使用例

全要素を覆う集合に、すでに覆った要素だけを含む負費用の集合を足すと、費用が下がる。

~~~cpp
#include "daily/optimization/MaskSetCover.hpp"
#include <cassert>
#include <cstddef>
#include <vector>

int main() {
    using namespace eez::daily;
    const auto r = mask_set_cover(2, { {0b11,6}, {0b01,-2}, {0b10,8}});
    assert(r && r->cost == 4);
    assert(r->indices == (std::vector<std::size_t>{0,1}));
}
~~~

## 制約（適用条件）

- $0\leq N\leq22$。各マスクの立っているビットは添字 $[0,N)$ に限る。要素数またはマスクが範囲外なら `std::invalid_argument`。任意の集合選択の費用和が `long long` に収まることが前提。加算のオーバーフローを検出する実装ではない。
- 集合数 $M>0$ で時間 $O(M2^N)$。空間は $O(2^N)$ 語と $O(M2^N)$ ビット。集合なしでも状態表の初期化に $O(2^N)$ 時間を使う。
