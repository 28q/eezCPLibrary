---
title: 単純多角形を直線で切った区間列
documentation_of: ../../daily/geometry/PolygonLineSection.hpp
---

凹凸を問わない単純多角形と直線に対して、両方に含まれる部分を、直線上の閉区間の列として求める。

## API

- `eez::daily::planar::polygon_line_section(polygon,origin,direction,eps)`：昇順の閉区間 `{lo,hi}`。点は長さ0の区間で、境界に重なる部分も含む。
- 直線上での座標は `origin + t * unit(direction)`。方向は非零、`eps` は直線に垂直な距離の許容値（有限非負、既定0）。
- 頂点は周回順で開始点を末尾に繰り返さない。穴なし。点・線分に退化した入力も可。

`Point` の有限な値を用いる。丸め誤差を含み、近接した交点の順序やほぼ接する配置の分類には注意する。
交差位置を整列し、偶奇で内部区間を作る。時間 $O(N\log(N+1))$、領域 $O(N)$。

## 適用例

「指定した切断線が敷地内を通る各区間と、通過長の合計を求める」。
