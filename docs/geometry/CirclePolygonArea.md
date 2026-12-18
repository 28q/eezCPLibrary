---
title: 円板と単純多角形の共通面積
documentation_of: ../../daily/geometry/CirclePolygonArea.hpp
---

円板と単純な多角形に対して、両方に含まれる領域の面積を求める。

## API

- `eez::daily::planar::circle_polygon_area(polygon, center, radius)`：非負の共通面積を `long double` で返す。
- 頂点は周回順で、時計回り・反時計回りのどちらでもよい。凹多角形にも対応。穴は指定しない。頂点数が3未満または半径が0なら0。

頂点と中心は `PlanarProjection.hpp` の `Point`。入力は有限で、座標・半径の絶対値は $10^{12}$ 以下を想定する。
辺を円周との交点で分け、内側は三角形、外側は扇形の符号付き面積を加算する。
頂点数 $N$ に対して時間 $O(N)$、追加領域 $O(1)$。丸め誤差を含み、非常に小さな共通面積の相対精度は保証しない。
