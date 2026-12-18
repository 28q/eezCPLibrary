---
title: 単純多角形内に収まる最大円板の近似
documentation_of: ../../daily/geometry/LargestInscribedDisk.hpp
---

単純多角形に対して、その内部・境界に収まる円板の最大半径と中心を近似する。

## API

- `eez::daily::planar::largest_inscribed_disk(polygon,radius_gap,max_cells=100000)`：`center,radius` は現在の候補、`upper_estimate` は最大半径の上限の数値推定。
- `converged` は推定上限と候補の差が正の許容値 `radius_gap` 以下になったことを表す。指定セル数に達した場合は未収束の候補を返す。
- `evaluated_cells` は実際に評価した長方形の数。多角形は穴なし・非退化・周回順、各座標の絶対値は有限で $10^{12}$ 以下。

符号付き境界距離が1-Lipschitzであることを使い、上限の大きい長方形を二分する。
頂点数 $N$、評価したセル数 $K$ に対し時間 $O(K(N+\log(K+1)))$、追加領域 $O(K)$。
丸め誤差のため厳密な内接判定や厳密上界を保証するものではない。

## 適用例

「凹形の敷地内で境界から最も遠い場所を、指定半径精度または探索予算で求める」。
