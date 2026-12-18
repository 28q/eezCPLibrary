---
title: 円への接点と二円の共通接線
documentation_of: ../../daily/geometry/CircleTangents.hpp
---

円と点、または正半径を持つ2つの円に対して、接点と共通接線を求める。

## API

名前空間は `eez::daily::planar`。点型は `PlanarProjection.hpp` の `Point`。

- `tangent_points(center,r,source,eps)`：点 `source` を通る接線の接点を $0,1,2$ 個返す。
- `common_tangents(a,r,b,s,eps)`：2円の共通接線を列挙する。同一円のみ `infinite=true`。
- `lines` の要素は第1・第2円との接点 `first,second` と、接線の単位法線 `normal`。接点が一致する場合も法線で直線を復元できる。 `external` は両円が接線の同じ側か。

各操作 $O(1)$。半径は有限正、座標と半径の絶対値は $10^{12}$ 以下を想定。
`eps` は比較対象ごとの相対許容値（既定は機械イプシロンの $64$ 倍、$0\leq\texttt{eps}<1$）。誤差域では厳密な本数判定を保証しない。
