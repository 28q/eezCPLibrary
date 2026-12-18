---
title: 軸平行長方形の重なり組と長方形ごとの相手数
documentation_of: ../../daily/geometry/RectangleOverlapCount.hpp
---

軸平行長方形の列に対して、正の面積で重なる組の総数と、各長方形が重なる相手の数を求める。

## API

- `rectangle_overlap_count(rectangles)`：`pairs` に順序を区別しない組数、`by_rectangle` に入力順の隣接数を返す。
- `OverlapRectangle{xl,xr,yl,yr}` は半開区間の直積。空の長方形は重なりなし。逆転した区間は例外。
- 座標は符号付き64ビットの全範囲。辺・頂点だけが接するときは数えない。同一長方形も入力番号が違えば区別する。

座標を圧縮し、現在の区間とこれまでに現れた区間を走査線に沿って集計する。時間 $O(N\log(N+1))$、領域 $O(N)$。

## 適用例

「配置された長方形の衝突グラフを列挙せずに、辺数と各頂点の次数だけを求める」。
