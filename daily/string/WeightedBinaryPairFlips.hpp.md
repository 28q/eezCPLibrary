---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_weighted_binary_pair_flips.cpp
    title: tests/daily_weighted_binary_pair_flips.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/WeightedBinaryPairFlips.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/WeightedBinaryPairFlips.hpp
  bundledCode: "#line 2 \"daily/string/WeightedBinaryPairFlips.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/WeightedBinaryPairFlips.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <string_view>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nenum class BinaryPairFlipKind { arbitrary_pair,\
    \ adjacent_walk };\nstruct BinaryPairFlipBlock {\n    BinaryPairFlipKind kind;\n\
    \    std::size_t left, right; // endpoints inclusive, left < right\n};\nstruct\
    \ WeightedBinaryPairFlipPlan {\n    std::uint64_t cost;\n    std::size_t operations;\
    \ // actual number of elementary flips, not the optimized quantity\n    std::vector<BinaryPairFlipBlock>\
    \ blocks;\n};\nnamespace weighted_binary_pair_flip_detail {\nusing Cost = std::optional<std::uint64_t>;\
    \ // inside the DP, nullopt represents an exceeded price\ninline Cost extend(Cost\
    \ a, std::size_t d, std::uint64_t unit) {\n    if (!a || (unit != 0 && d > (std::numeric_limits<std::uint64_t>::max()\
    \ - *a) / unit))\n        return std::nullopt;\n    return *a + static_cast<std::uint64_t>(d)\
    \ * unit;\n}\ntemplate<class Trace>\ninline Cost solve(std::string_view p, std::string_view\
    \ q, std::uint64_t x, std::uint64_t y, Trace trace) {\n    if (p.size() != q.size())\
    \ return std::nullopt;\n    Cost prev = 0, prev2;\n    std::size_t m = 0, last\
    \ = 0;\n    for (std::size_t i = 0; i < p.size(); ++i) {\n        if ((p[i] !=\
    \ '0' && p[i] != '1') || (q[i] != '0' && q[i] != '1')) return std::nullopt;\n\
    \        if (p[i] == q[i]) continue;\n        ++m;\n        // Endpoints left\
    \ for arbitrary pairs have the same parity as m.\n        // Charge the pair only\
    \ on its second endpoint: no doubled prices.\n        auto unpaired = extend(prev,\
    \ m % 2 == 0, x);\n        auto walk = extend(prev2, i - last, y);\n        const\
    \ bool take_walk = walk && (!unpaired || *walk < *unpaired);\n        trace(i,\
    \ take_walk);\n        prev2 = prev;\n        prev = take_walk ? walk : unpaired;\n\
    \        last = i;\n    }\n    if (m % 2) return std::nullopt;\n    if (!prev)\
    \ throw std::overflow_error(\"minimum binary pair flip cost exceeds uint64_t\"\
    );\n    return prev;\n}\n} // namespace weighted_binary_pair_flip_detail\n\n//\
    \ Flip ANY two distinct bits in p at price x. Neighbors may alternatively be flipped\
    \ at price y.\ninline std::optional<std::uint64_t> weighted_binary_pair_flip_cost(\n\
    \        std::string_view p, std::string_view q, std::uint64_t x, std::uint64_t\
    \ y) {\n    return weighted_binary_pair_flip_detail::solve(p, q, x, y, [](std::size_t,\
    \ bool) {});\n}\n\ninline std::optional<WeightedBinaryPairFlipPlan> weighted_binary_pair_flip_plan(\n\
    \        std::string_view p, std::string_view q, std::uint64_t x, std::uint64_t\
    \ y) {\n    std::vector<std::size_t> pos;\n    std::vector<bool> use_walk;\n \
    \   const auto cost = weighted_binary_pair_flip_detail::solve(p,q,x,y,[&](std::size_t\
    \ i, bool walk) {\n        pos.push_back(i); use_walk.push_back(walk);\n    });\n\
    \    if (!cost) return std::nullopt;\n    WeightedBinaryPairFlipPlan plan{*cost,\
    \ 0, {}};\n    std::size_t waiting = p.size();\n    for (std::size_t k = pos.size();\
    \ k > 0;) {\n        if (use_walk[k-1]) {\n            const auto l = pos[k-2],\
    \ r = pos[k-1];\n            plan.blocks.push_back({BinaryPairFlipKind::adjacent_walk,l,r});\n\
    \            plan.operations += r - l;\n            k -= 2;\n        } else {\n\
    \            const auto i = pos[--k];\n            if (waiting == p.size()) waiting\
    \ = i;\n            else {\n                plan.blocks.push_back({BinaryPairFlipKind::arbitrary_pair,i,waiting});\n\
    \                ++plan.operations; waiting = p.size();\n            }\n     \
    \   }\n    }\n    return plan;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/WeightedBinaryPairFlips.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/WeightedBinaryPairFlips.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <string_view>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nenum class BinaryPairFlipKind { arbitrary_pair,\
    \ adjacent_walk };\nstruct BinaryPairFlipBlock {\n    BinaryPairFlipKind kind;\n\
    \    std::size_t left, right; // endpoints inclusive, left < right\n};\nstruct\
    \ WeightedBinaryPairFlipPlan {\n    std::uint64_t cost;\n    std::size_t operations;\
    \ // actual number of elementary flips, not the optimized quantity\n    std::vector<BinaryPairFlipBlock>\
    \ blocks;\n};\nnamespace weighted_binary_pair_flip_detail {\nusing Cost = std::optional<std::uint64_t>;\
    \ // inside the DP, nullopt represents an exceeded price\ninline Cost extend(Cost\
    \ a, std::size_t d, std::uint64_t unit) {\n    if (!a || (unit != 0 && d > (std::numeric_limits<std::uint64_t>::max()\
    \ - *a) / unit))\n        return std::nullopt;\n    return *a + static_cast<std::uint64_t>(d)\
    \ * unit;\n}\ntemplate<class Trace>\ninline Cost solve(std::string_view p, std::string_view\
    \ q, std::uint64_t x, std::uint64_t y, Trace trace) {\n    if (p.size() != q.size())\
    \ return std::nullopt;\n    Cost prev = 0, prev2;\n    std::size_t m = 0, last\
    \ = 0;\n    for (std::size_t i = 0; i < p.size(); ++i) {\n        if ((p[i] !=\
    \ '0' && p[i] != '1') || (q[i] != '0' && q[i] != '1')) return std::nullopt;\n\
    \        if (p[i] == q[i]) continue;\n        ++m;\n        // Endpoints left\
    \ for arbitrary pairs have the same parity as m.\n        // Charge the pair only\
    \ on its second endpoint: no doubled prices.\n        auto unpaired = extend(prev,\
    \ m % 2 == 0, x);\n        auto walk = extend(prev2, i - last, y);\n        const\
    \ bool take_walk = walk && (!unpaired || *walk < *unpaired);\n        trace(i,\
    \ take_walk);\n        prev2 = prev;\n        prev = take_walk ? walk : unpaired;\n\
    \        last = i;\n    }\n    if (m % 2) return std::nullopt;\n    if (!prev)\
    \ throw std::overflow_error(\"minimum binary pair flip cost exceeds uint64_t\"\
    );\n    return prev;\n}\n} // namespace weighted_binary_pair_flip_detail\n\n//\
    \ Flip ANY two distinct bits in p at price x. Neighbors may alternatively be flipped\
    \ at price y.\ninline std::optional<std::uint64_t> weighted_binary_pair_flip_cost(\n\
    \        std::string_view p, std::string_view q, std::uint64_t x, std::uint64_t\
    \ y) {\n    return weighted_binary_pair_flip_detail::solve(p, q, x, y, [](std::size_t,\
    \ bool) {});\n}\n\ninline std::optional<WeightedBinaryPairFlipPlan> weighted_binary_pair_flip_plan(\n\
    \        std::string_view p, std::string_view q, std::uint64_t x, std::uint64_t\
    \ y) {\n    std::vector<std::size_t> pos;\n    std::vector<bool> use_walk;\n \
    \   const auto cost = weighted_binary_pair_flip_detail::solve(p,q,x,y,[&](std::size_t\
    \ i, bool walk) {\n        pos.push_back(i); use_walk.push_back(walk);\n    });\n\
    \    if (!cost) return std::nullopt;\n    WeightedBinaryPairFlipPlan plan{*cost,\
    \ 0, {}};\n    std::size_t waiting = p.size();\n    for (std::size_t k = pos.size();\
    \ k > 0;) {\n        if (use_walk[k-1]) {\n            const auto l = pos[k-2],\
    \ r = pos[k-1];\n            plan.blocks.push_back({BinaryPairFlipKind::adjacent_walk,l,r});\n\
    \            plan.operations += r - l;\n            k -= 2;\n        } else {\n\
    \            const auto i = pos[--k];\n            if (waiting == p.size()) waiting\
    \ = i;\n            else {\n                plan.blocks.push_back({BinaryPairFlipKind::arbitrary_pair,i,waiting});\n\
    \                ++plan.operations; waiting = p.size();\n            }\n     \
    \   }\n    }\n    return plan;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/WeightedBinaryPairFlips.hpp
  requiredBy:
  - tests/daily_weighted_binary_pair_flips.cpp
  timestamp: '2026-12-24 01:28:22+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/WeightedBinaryPairFlips.hpp
layout: document
title: "\u4EFB\u610F\u306E 2 \u30D3\u30C3\u30C8\u30FB\u96A3\u63A5 2 \u30D3\u30C3\u30C8\
  \u306E\u53CD\u8EE2\u3067\u5217\u3092\u4E00\u81F4\u3055\u305B\u308B\u6700\u5C0F\u8CBB\
  \u7528"
---

## 問題

等長の二進列 $P,Q$ と非負整数 $X,Y$ が与えられる。$P$ の異なる 2 ビットを同時に反転する。任意の 2 位置なら費用 $X$、隣り合う 2 位置なら代わりに費用 $Y$ でもよい。$P$ を固定された $Q$ に一致させる最小費用と、その費用を達成する手順を求める。

隣接する 2 位置でも $X$ を選べる。例えば $X=2,Y=9$ なら `00` を `11` にする費用は $2$。$X$ を非隣接のみに使える問題とは異なる。

## API

- `weighted_binary_pair_flip_cost(P,Q,X,Y)`：最小費用を `optional<uint64_t>` で返す。
- `weighted_binary_pair_flip_plan(P,Q,X,Y)`：`cost`（最小費用）、`operations`（この手順の実際の操作数）、`blocks`（圧縮手順）を返す。操作数は最小化していない。
- 1 ブロックの両端 $(l,r)$ は 0 始まり、$l<r$。`arbitrary_pair` は両端を 1 回だけ反転し、費用は $X$。`adjacent_walk` は $(l,l+1),\ldots,(r-1,r)$ の各対を順に反転し、$r-l$ 手、費用は $(r-l)Y$。**区間中の全ビットを一度ずつ反転する操作ではない。**

文字列は `string_view`、価格は `uint64_t`。長さ不一致、非二進文字、不一致が奇数個なら `nullopt`。空列同士や同一の有効な列は費用 0。$X$ または $Y$ が 0 でも使える。到達できても最小費用自体が `uint64_t` に入らなければ `overflow_error`。

~~~cpp
#include "daily/string/WeightedBinaryPairFlips.hpp"
#include <cassert>
int main() {
    auto w = eez::daily::weighted_binary_pair_flip_plan("00000","10001",5,1);
    assert(w && w->cost == 4 && w->operations == 4);
    assert(w->blocks.size() == 1);
    auto b = w->blocks.front();
    assert(b.kind == eez::daily::BinaryPairFlipKind::adjacent_walk && b.left == 0 && b.right == 4);
}
~~~

## なぜ連続した不一致対だけでよいか

各操作を位置間の辺と考えると、次数が奇数の頂点はちょうど不一致位置である。辺の多重集合をそれらを結ぶ道と閉路に分け、非負費用なので閉路は捨ててよい。任意対の辺を含む道は両端の直接反転 1 手（費用 $X$）に縮められる。隣接辺ばかりの道は両端間の直進に縮められる。逆に、このような不一致のペア分けを実行すれば、内部の頂点は偶数回反転して打ち消し合う。

直進を使う端点だけを昇順に並べると、1・2 番目、3・4 番目、…の組にするのが距離和最小である。奇数個目の端点とその次の端点の間は、どのペア分けでも少なくとも 1 回通るため。この直進区間は互いに交わらない。もし区間の中に任意対用の不一致が残っていれば、区間左端から最も近い不一致までに直進を短縮し、元の右端を任意対用に回せる。任意対用は残った端点を 2 個ずつ組にするだけでよい。従って最適解の一つでは、直進の両端は**元の不一致列で連続**している。

## DP と計算量

昇順の不一致位置を $t_1,\ldots,t_M$ とする。先頭 $k$ 個のうち、直進に使わない端点は全体で $k$ と同じ偶奇。任意対の料金は 2 個目・4 個目・…で初めて課金する。$D_0=0$ とし、$D_k$ は次の候補の小さい方である。

- $t_k$ を任意対用に残す：$D_{k-1}$ に、$k$ が偶数なら $X$、奇数なら 0 を加える。
- $k\ge2$ で直進する：$D_{k-2}+(t_k-t_{k-1})Y$。

$M$ が偶数なら $D_M$ が答え。時間 $O(N)$。費用のみなら追加領域 $O(1)$、手順の復元には $O(M)$ 領域を使う（$N$ は列長）。コードは費用を倍にせず、加算・乗算の範囲を先に検査する。

[LeetCode 2896](https://leetcode.com/problems/apply-operations-to-make-two-strings-equal/) は $Y=1$ の場合。小規模な全二進列対・ゼロ費用や同額を含む複数の価格で、実際の反転を辺にした最短路と照合する。
