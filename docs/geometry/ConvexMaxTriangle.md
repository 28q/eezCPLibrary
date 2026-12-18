---
title: 凸多角形の頂点から最大面積の三角形
documentation_of: ../../daily/geometry/ConvexMaxTriangle.hpp
---

凸多角形の頂点列に対して、そのうち3頂点を結んだ三角形の最大面積と頂点の添字を求める。

## API

- `eez::daily::convex_max_triangle(points)`：`std::span<const IntPoint>` を受け取り、`std::optional<ConvexTriangle>` を返す。`indices` は渡した頂点列上の昇順の0始まり添字、`area_twice` は正の面積の2倍（`std::int64_t`）。最大面積が複数なら一例。3頂点未満では `std::nullopt`。

入力は厳密凸で反時計回りの周回順。座標は $[-10^9,10^9]$。同じ始点を末尾に追加せず、途中の共線点を除く。実装は順序や凸性を検査しない。凸包で前処理したときの戻り値は凸包上の添字であり、最初の点集合の番号が必要なら対応を保持する。
1頂点を固定し、次の頂点を進めながら外積最大の頂点を単調に更新する。時間 $O(N^2)$、追加領域 $O(1)$。
