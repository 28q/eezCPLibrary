---
title: 直線配置で平面が分割される領域数
documentation_of: ../../daily/geometry/LineArrangementRegions.hpp
---

平面上の直線の列に対して、直線を順に追加したときの領域数の増加と、最終的な領域数を求める。

## API

- `line_arrangement_regions(lines)`：`total` は最終領域数、`added[i]` は直線 $i$ による増加。
- `IntegerPlaneLine{a,b,c}` は $ax+by+c=0$。係数は絶対値 $10^9$ 以下、$a,b$ は同時に0でないこと。同一直線を追加しても増加は0。

新しい直線上にある相異なる交点を正規化した有理座標で列挙し、交点数に1を足す。複数直線の共点や平行線にも対応。
直線数 $N$ に対して時間 $O(N^2\log(N+1))$、領域 $O(N)$。

## 適用例

「直線を1本ずつ引いたとき、平行・重複・3本以上の共点も含めて平面の領域を数える」。
