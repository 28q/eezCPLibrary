---
title: 直交多角形の論理演算と境界輪郭
documentation_of: ../../daily/geometry/OrthogonalPolygonBoolean.hpp
---

縦横の辺だけからなる2つの多角形集合に対して、和・積・差・対称差の面積、周長、境界を求める。

## API

- `orthogonal_polygon_boolean(a,b,operation,cell_budget)`：`a,b` は整数頂点の輪郭の列。`area,perimeter,contours` を返す。
- `OrthogonalBoolean` は `combine`（和）、`intersection`（積）、`difference`（AからBを除く）、`reverse_difference`、`symmetric_difference`。
- 各入力の内部は輪郭の偶奇で定義し、穴を指定できる。輪郭の向きは任意、閉じるための始点の繰り返しは不可。結果は面積のある成分に正則化し、点や線分のみの接触は残さない。
- 出力辺の左側に領域がある。輪郭は圧縮格子の辺まで細分され、途中の共線点を含み得る。周長は穴も含む。

座標は符号付き64ビット全範囲。面積・周長の符号なし64ビットの上限を超えれば例外。
頂点数の総和 $N$、圧縮後の格子セル数 $S$ に対して時間 $O(N\log(N+1)+S)$、領域 $O(N+S)$。
セル数が `cell_budget`（既定200万）を超える場合は例外。

## 適用例

「縦横の辺でできた2つの敷地図から、重複部分や差分の境界線を復元する」。
