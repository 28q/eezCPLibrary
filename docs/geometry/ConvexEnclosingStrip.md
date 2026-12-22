---
title: 凸多角形を挟む最小幅の平行帯
documentation_of: ../../daily/geometry/ConvexEnclosingStrip.hpp
---

凸多角形に対して、全頂点を挟む2本の平行な直線の最小間隔と、その支持点を求める。

## API

- `eez::daily::minimum_convex_strip(vertices)`：`std::span<const IntPoint>` を受け取り、`std::optional<ConvexEnclosingStrip>` を返す。`width` は最小幅の近似値。 `edge_start` から次の頂点に向かう辺が一方の直線を定め、`opposite` の頂点がその対向支持点。いずれの添字も0始まりで、最後の頂点の次は最初の頂点。
- 空なら `std::nullopt`。1・2頂点なら幅0、`edge_start=0` と `opposite=N-1`。1頂点では支持辺を表す実際の線分はない。
- 3頂点以上の入力は反時計回りの真に凸な頂点列（途中の一直線上の頂点と末尾の重複始点を除く）。点集合から出発する場合は、[ConvexHull.hpp](https://28q.github.io/eezCPLibrary/daily/geometry/ConvexHull.hpp.html) を別途インクルードし、`eez::daily::convex_hull(points)` の既定値で前処理できる。

各座標は $[-10^9,10^9]$。頂点数 $N$ に対し $O(N)$ 時間・$O(1)$ 追加空間。支持点の判定には整数の外積を使うが、幅の比較と値は `long double`。ほぼ同じ幅を区別する厳密な順位や、同点時の支持点は保証しない。
