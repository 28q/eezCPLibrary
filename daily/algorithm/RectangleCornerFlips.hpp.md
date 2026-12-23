---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_rectangle_corner_flips.cpp
    title: tests/daily_rectangle_corner_flips.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RectangleCornerFlips.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RectangleCornerFlips.hpp
  bundledCode: "#line 2 \"daily/algorithm/RectangleCornerFlips.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/RectangleCornerFlips.hpp.html\n\
    #include <algorithm>\n#include <concepts>\n#include <cstddef>\n#include <limits>\n\
    #include <optional>\n#include <ranges>\n#include <stdexcept>\n#include <type_traits>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct RectangleCornerFlip\
    \ {\n    std::size_t top, bottom, left, right;  // inclusive corner cells; top\
    \ < bottom, left < right\n};\nstruct RectangleCornerFlipPlan {\n    std::vector<RectangleCornerFlip>\
    \ moves;\n    std::size_t lower_bound = 0;          // ceil(number of mismatches\
    \ / 4)\n    bool certified_minimum() const { return moves.size() == lower_bound;\
    \ }\n};\n\nnamespace rectangle_corner_detail {\nusing U = std::size_t;\n\ntemplate<class\
    \ Grid>\nstd::pair<U,U> shape(const Grid& g) {\n    const U h = g.size(), w =\
    \ h ? g[0].size() : 0;\n    for (const auto& row : g)\n        if (row.size()\
    \ != w) throw std::invalid_argument(\"ragged rectangle corner grid\");\n    return\
    \ {h,w};\n}\n\ntemplate<class Row>\nbool read(const Row& r, U j) {\n    using\
    \ Cell = std::ranges::range_value_t<Row>;\n    static_assert(std::integral<Cell>);\n\
    \    const Cell v = r[j];\n    if constexpr (std::same_as<Cell,char>) {\n    \
    \    if (v == '0' || v == '1') return v == '1';\n    }\n    if (v == 0 || v ==\
    \ 1) return v != 0;\n    throw std::invalid_argument(\"rectangle corner grid requires\
    \ binary cells\");\n}\n\nstruct Stats {\n    U h = 0, w = 0, mismatches = 0, row\
    \ = 0, col = 0, row_max = 0, col_max = 0;\n};\ntemplate<class P, class Q>\nstd::optional<Stats>\
    \ scan(const P& p, const Q& q) {\n    const auto [h,w] = shape(p);\n    if (shape(q)\
    \ != std::pair{h,w}) return std::nullopt;\n    Stats out;\n    out.h = h; out.w\
    \ = w;\n    std::vector<U> columns(w);\n    bool even = true;\n    for (U i =\
    \ 0; i < h; ++i) {\n        U row = 0;\n        for (U j = 0; j < w; ++j) if (read(p[i],\
    \ j) != read(q[i], j)) {\n            ++row; ++columns[j];\n        }\n      \
    \  even &= row % 2 == 0;\n        if (row > out.row_max) { out.row = i; out.row_max\
    \ = row; }\n        if (row > std::numeric_limits<U>::max() - out.mismatches)\n\
    \            throw std::overflow_error(\"rectangle corner mismatch count\");\n\
    \        out.mismatches += row;\n    }\n    for (U j = 0; j < w; ++j) {\n    \
    \    even &= columns[j] % 2 == 0;\n        if (columns[j] > out.col_max) { out.col\
    \ = j; out.col_max = columns[j]; }\n    }\n    if (!even) return std::nullopt;\n\
    \    return out;\n}\n\n// An adjacent 2x2 square at (i,j) must be used with the\
    \ parity of the\n// inclusive 2D prefix of mismatches ending at (i,j).\ntemplate<class\
    \ P, class Q, class Emit>\nbool adjacent(const P& p, const Q& q, Emit emit) {\n\
    \    const auto [h,w] = shape(p);\n    if (shape(q) != std::pair{h,w}) return\
    \ false;\n    std::vector<bool> column_prefix(w);\n    bool feasible = true;\n\
    \    for (U i = 0; i < h; ++i) {\n        bool prefix = false;\n        for (U\
    \ j = 0; j < w; ++j) {\n            if (read(p[i], j) != read(q[i], j)) column_prefix[j].flip();\n\
    \            prefix ^= column_prefix[j];\n            if (prefix) {\n        \
    \        if (i + 1 < h && j + 1 < w) emit(i,j);\n                else feasible\
    \ = false;\n            }\n        }\n    }\n    return feasible;\n}\n}  // namespace\
    \ rectangle_corner_detail\n\n// Both arbitrary rectangle corners and adjacent\
    \ 2x2 flips have exactly this reachability test.\ntemplate<class P, class Q>\n\
    bool rectangle_corner_flips_reachable(const P& p, const Q& q) {\n    return rectangle_corner_detail::scan(p,\
    \ q).has_value();\n}\n\n// Uses one common pivot row or column. Always a feasible\
    \ witness when present;\n// not generally shortest. At most twice the optimum,\
    \ exact when certified_minimum().\ntemplate<class P, class Q>\nstd::optional<RectangleCornerFlipPlan>\
    \ rectangle_corner_flip_plan(const P& p, const Q& q) {\n    using namespace rectangle_corner_detail;\n\
    \    const auto s = scan(p, q);\n    if (!s) return std::nullopt;\n    RectangleCornerFlipPlan\
    \ result;\n    if (!s->mismatches) return result;\n    result.lower_bound = s->mismatches\
    \ / 4 + (s->mismatches % 4 != 0);\n    result.moves.reserve((s->mismatches - std::max(s->row_max,\
    \ s->col_max)) / 2);\n    if (s->row_max >= s->col_max) {\n        for (U i =\
    \ 0; i < s->h; ++i) if (i != s->row) {\n            U left = s->w;\n         \
    \   for (U j = 0; j < s->w; ++j) if (read(p[i], j) != read(q[i], j)) {\n     \
    \           if (left == s->w) left = j;\n                else {\n            \
    \        result.moves.push_back({std::min(i,s->row), std::max(i,s->row), left,\
    \ j});\n                    left = s->w;\n                }\n            }\n \
    \       }\n    } else {\n        std::vector<U> top(s->w, s->h);\n        for\
    \ (U i = 0; i < s->h; ++i) for (U j = 0; j < s->w; ++j)\n            if (j !=\
    \ s->col && read(p[i], j) != read(q[i], j)) {\n                if (top[j] == s->h)\
    \ top[j] = i;\n                else {\n                    result.moves.push_back({top[j],\
    \ i, std::min(j,s->col), std::max(j,s->col)});\n                    top[j] = s->h;\n\
    \                }\n            }\n    }\n    return result;\n}\n\n// Exactly\
    \ the minimum count when only adjacent 2x2 squares are allowed.\ntemplate<class\
    \ P, class Q>\nstd::optional<std::size_t> adjacent_square_corner_flip_count(const\
    \ P& p, const Q& q) {\n    std::size_t count = 0;\n    if (!rectangle_corner_detail::adjacent(p,\
    \ q, [&](std::size_t, std::size_t) {\n        if (count == std::numeric_limits<std::size_t>::max())\n\
    \            throw std::overflow_error(\"adjacent corner flip count\");\n    \
    \    ++count;\n    })) return std::nullopt;\n    return count;\n}\ntemplate<class\
    \ P, class Q>\nstd::optional<std::vector<RectangleCornerFlip>> adjacent_square_corner_flip_plan(const\
    \ P& p, const Q& q) {\n    std::vector<RectangleCornerFlip> moves;\n    if (!rectangle_corner_detail::adjacent(p,\
    \ q, [&](std::size_t i, std::size_t j) {\n        moves.push_back({i, i+1, j,\
    \ j+1});\n    })) return std::nullopt;\n    return moves;\n}\n\n}  // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RectangleCornerFlips.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RectangleCornerFlips.hpp.html\n\
    #include <algorithm>\n#include <concepts>\n#include <cstddef>\n#include <limits>\n\
    #include <optional>\n#include <ranges>\n#include <stdexcept>\n#include <type_traits>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct RectangleCornerFlip\
    \ {\n    std::size_t top, bottom, left, right;  // inclusive corner cells; top\
    \ < bottom, left < right\n};\nstruct RectangleCornerFlipPlan {\n    std::vector<RectangleCornerFlip>\
    \ moves;\n    std::size_t lower_bound = 0;          // ceil(number of mismatches\
    \ / 4)\n    bool certified_minimum() const { return moves.size() == lower_bound;\
    \ }\n};\n\nnamespace rectangle_corner_detail {\nusing U = std::size_t;\n\ntemplate<class\
    \ Grid>\nstd::pair<U,U> shape(const Grid& g) {\n    const U h = g.size(), w =\
    \ h ? g[0].size() : 0;\n    for (const auto& row : g)\n        if (row.size()\
    \ != w) throw std::invalid_argument(\"ragged rectangle corner grid\");\n    return\
    \ {h,w};\n}\n\ntemplate<class Row>\nbool read(const Row& r, U j) {\n    using\
    \ Cell = std::ranges::range_value_t<Row>;\n    static_assert(std::integral<Cell>);\n\
    \    const Cell v = r[j];\n    if constexpr (std::same_as<Cell,char>) {\n    \
    \    if (v == '0' || v == '1') return v == '1';\n    }\n    if (v == 0 || v ==\
    \ 1) return v != 0;\n    throw std::invalid_argument(\"rectangle corner grid requires\
    \ binary cells\");\n}\n\nstruct Stats {\n    U h = 0, w = 0, mismatches = 0, row\
    \ = 0, col = 0, row_max = 0, col_max = 0;\n};\ntemplate<class P, class Q>\nstd::optional<Stats>\
    \ scan(const P& p, const Q& q) {\n    const auto [h,w] = shape(p);\n    if (shape(q)\
    \ != std::pair{h,w}) return std::nullopt;\n    Stats out;\n    out.h = h; out.w\
    \ = w;\n    std::vector<U> columns(w);\n    bool even = true;\n    for (U i =\
    \ 0; i < h; ++i) {\n        U row = 0;\n        for (U j = 0; j < w; ++j) if (read(p[i],\
    \ j) != read(q[i], j)) {\n            ++row; ++columns[j];\n        }\n      \
    \  even &= row % 2 == 0;\n        if (row > out.row_max) { out.row = i; out.row_max\
    \ = row; }\n        if (row > std::numeric_limits<U>::max() - out.mismatches)\n\
    \            throw std::overflow_error(\"rectangle corner mismatch count\");\n\
    \        out.mismatches += row;\n    }\n    for (U j = 0; j < w; ++j) {\n    \
    \    even &= columns[j] % 2 == 0;\n        if (columns[j] > out.col_max) { out.col\
    \ = j; out.col_max = columns[j]; }\n    }\n    if (!even) return std::nullopt;\n\
    \    return out;\n}\n\n// An adjacent 2x2 square at (i,j) must be used with the\
    \ parity of the\n// inclusive 2D prefix of mismatches ending at (i,j).\ntemplate<class\
    \ P, class Q, class Emit>\nbool adjacent(const P& p, const Q& q, Emit emit) {\n\
    \    const auto [h,w] = shape(p);\n    if (shape(q) != std::pair{h,w}) return\
    \ false;\n    std::vector<bool> column_prefix(w);\n    bool feasible = true;\n\
    \    for (U i = 0; i < h; ++i) {\n        bool prefix = false;\n        for (U\
    \ j = 0; j < w; ++j) {\n            if (read(p[i], j) != read(q[i], j)) column_prefix[j].flip();\n\
    \            prefix ^= column_prefix[j];\n            if (prefix) {\n        \
    \        if (i + 1 < h && j + 1 < w) emit(i,j);\n                else feasible\
    \ = false;\n            }\n        }\n    }\n    return feasible;\n}\n}  // namespace\
    \ rectangle_corner_detail\n\n// Both arbitrary rectangle corners and adjacent\
    \ 2x2 flips have exactly this reachability test.\ntemplate<class P, class Q>\n\
    bool rectangle_corner_flips_reachable(const P& p, const Q& q) {\n    return rectangle_corner_detail::scan(p,\
    \ q).has_value();\n}\n\n// Uses one common pivot row or column. Always a feasible\
    \ witness when present;\n// not generally shortest. At most twice the optimum,\
    \ exact when certified_minimum().\ntemplate<class P, class Q>\nstd::optional<RectangleCornerFlipPlan>\
    \ rectangle_corner_flip_plan(const P& p, const Q& q) {\n    using namespace rectangle_corner_detail;\n\
    \    const auto s = scan(p, q);\n    if (!s) return std::nullopt;\n    RectangleCornerFlipPlan\
    \ result;\n    if (!s->mismatches) return result;\n    result.lower_bound = s->mismatches\
    \ / 4 + (s->mismatches % 4 != 0);\n    result.moves.reserve((s->mismatches - std::max(s->row_max,\
    \ s->col_max)) / 2);\n    if (s->row_max >= s->col_max) {\n        for (U i =\
    \ 0; i < s->h; ++i) if (i != s->row) {\n            U left = s->w;\n         \
    \   for (U j = 0; j < s->w; ++j) if (read(p[i], j) != read(q[i], j)) {\n     \
    \           if (left == s->w) left = j;\n                else {\n            \
    \        result.moves.push_back({std::min(i,s->row), std::max(i,s->row), left,\
    \ j});\n                    left = s->w;\n                }\n            }\n \
    \       }\n    } else {\n        std::vector<U> top(s->w, s->h);\n        for\
    \ (U i = 0; i < s->h; ++i) for (U j = 0; j < s->w; ++j)\n            if (j !=\
    \ s->col && read(p[i], j) != read(q[i], j)) {\n                if (top[j] == s->h)\
    \ top[j] = i;\n                else {\n                    result.moves.push_back({top[j],\
    \ i, std::min(j,s->col), std::max(j,s->col)});\n                    top[j] = s->h;\n\
    \                }\n            }\n    }\n    return result;\n}\n\n// Exactly\
    \ the minimum count when only adjacent 2x2 squares are allowed.\ntemplate<class\
    \ P, class Q>\nstd::optional<std::size_t> adjacent_square_corner_flip_count(const\
    \ P& p, const Q& q) {\n    std::size_t count = 0;\n    if (!rectangle_corner_detail::adjacent(p,\
    \ q, [&](std::size_t, std::size_t) {\n        if (count == std::numeric_limits<std::size_t>::max())\n\
    \            throw std::overflow_error(\"adjacent corner flip count\");\n    \
    \    ++count;\n    })) return std::nullopt;\n    return count;\n}\ntemplate<class\
    \ P, class Q>\nstd::optional<std::vector<RectangleCornerFlip>> adjacent_square_corner_flip_plan(const\
    \ P& p, const Q& q) {\n    std::vector<RectangleCornerFlip> moves;\n    if (!rectangle_corner_detail::adjacent(p,\
    \ q, [&](std::size_t i, std::size_t j) {\n        moves.push_back({i, i+1, j,\
    \ j+1});\n    })) return std::nullopt;\n    return moves;\n}\n\n}  // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RectangleCornerFlips.hpp
  requiredBy:
  - tests/daily_rectangle_corner_flips.cpp
  timestamp: '2026-12-24 01:06:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RectangleCornerFlips.hpp
layout: document
title: "\u9577\u65B9\u5F62\u306E\u56DB\u9685\u3092\u53CD\u8EE2\u3057\u3066\u4E8C\u5024\
  \u76E4\u9762\u3092\u4E00\u81F4\u3055\u305B\u308B"
---

二値盤面 $P,Q$ が与えられる。一回の操作で、異なる二行と異なる二列を選び、その交点の **4 マスだけ** を反転する。$P$ を $Q$ にできるかを判定し、可能なら操作列を構成する。隣り合う二行・二列で作る $2\times2$ に限定する場合は、最小操作回数も求める。

| 操作 | 到達条件 | 返す操作列 |
|---|---|---|
| 任意の長方形の四隅 | すべての行・列の反転必要マス数が偶数 | 最適値の 2 倍以内。一般には最短でない |
| 隣接 $2\times2$ の 4 マス | 同上 | 常に最短 |

例えば目標との差が下の配置なら、左上と右下の $2\times2$ を一回ずつ反転して $2$ 手で足りる。任意長方形版の構成はこの例で $3$ 手を返すので、**出力の長さを一般の最小回数としては使わない**。

```text
1100
1100
0011
0011
```

## API

名前空間は `eez::daily`。盤面・各行とも添字アクセス、`size()`、範囲反復に対応すること。`vector<string>` の文字 `'0','1'`、または整数の $0,1$（`vector<vector<bool>>` を含む）を受け付ける。

- `rectangle_corner_flips_reachable(p,q)`：二つの操作規則に共通する到達判定。
- `rectangle_corner_flip_plan(p,q)`：任意長方形について `moves`（操作列）と `lower_bound`（最短回数の下界）を返す。`certified_minimum()` が真なら下界に一致し、最短と分かる。偽は「未証明」であり、「最短でない」とは限らない。
- `adjacent_square_corner_flip_count(p,q)`：隣接 $2\times2$ の最小回数。`adjacent_square_corner_flip_plan(p,q)` は最短操作列そのものを返す。
- 1 手は `{top,bottom,left,right}`。**4 個の添字は両端を含むマスの座標**で、$top<bottom$、$left<right$。
- 形が異なるか到達不能なら判定は偽、構成・回数は `std::nullopt`。等しい空盤面同士は $0$ 回。行の長さが不揃いなら `std::invalid_argument`、同じ形の盤面に二値でない要素がある場合も同例外。カウントする値は `size_t` の範囲。

~~~cpp
#include "daily/algorithm/RectangleCornerFlips.hpp"
#include <cassert>
#include <string>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::string> p{"000","000","000"}, q{"101","000","101"};
    auto plan = rectangle_corner_flip_plan(p, q);
    assert(plan && plan->certified_minimum() && plan->moves.size() == 1);
    assert(adjacent_square_corner_flip_count(p, q) == 4);
}
~~~

## なぜこの条件で十分か

差分盤面 $D$ の $1$ を不一致マスとする。四隅反転は各行・各列に $0$ 個または $2$ 個ずつ作用するので、各行・列の偶奇は変わらない。

**任意の長方形。** 基準の一行を決め、他の各行の不一致を 2 個ずつ組にする。組と同じ二列・基準行からなる長方形を反転すれば、その組を消し、基準行以外の別の行には触れない。最後に基準行だけが残るが、各列が偶数なのでそこも一致する。基準を列にする構成も同様。

全不一致数を $M$、一行または一列の不一致数の最大値を $L$ とすると、この最大をとる行または列を基準にした構成は $(M-L)/2$ 手。一手で直せるマスは高々 $4$ 個なので最小回数は $\lceil M/4\rceil$ 以上。したがって返す手数は最適値の 2 倍以内。特に二行または二列だけなら最短になる。

**隣接 $2\times2$。** $(i,j)$ を左上に持つ正方形を使用する回数の偶奇は、$D$ の $(0,0)$ から $(i,j)$ までの矩形に含まれる $1$ の偶奇に等しい。この範囲を奇数回だけ変えるのは左上が $(i,j)$ の一つの正方形だけだからである。最終行・最終列ではその位置から始められないので、そこで偶奇が $0$ であることが必要。これは各行・各列の偶数条件と同値。残りの箇所では偶奇が $1$ の正方形を各一度選ぶと $D$ がちょうど消える。必要な偶奇が一意で、二回ずつの余分な反転は無効なので最短。

## 計算量・検証

$H$ 行 $W$ 列。時間は各 API とも $O(HW)$（幅 0 では行長の確認に $O(H)$）、出力を除く追加空間は $O(W)$。最大 $4\times4$ のあらゆる差分盤面について、合法手のみを辺とする BFS で検証する。到達判定・隣接版の最短性・任意版の上界と下界を照合し、両方の証拠操作を再生する。
