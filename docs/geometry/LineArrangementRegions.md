---
title: 直線配置で平面が分割される領域数
documentation_of: ../../daily/geometry/LineArrangementRegions.hpp
---

## 問題

平面上の直線の列に対して、直線を順に追加したときの領域数の増加と、最終的な領域数を求める。

## API

- `line_arrangement_regions(lines)`：`total` は最終領域数、`added[i]` は直線 $i$（0-indexed）による増加。最初の平面を1領域と数えるため、入力が空なら `total=1` で `added` は空。
- `IntegerPlaneLine{a,b,c}` は $ax+by+c=0$。係数は絶対値 $10^9$ 以下、$a,b$ は同時に0でないこと。範囲外の係数や $a=b=0$ は `std::invalid_argument`。係数の符号や倍率が異なっても同一直線なら増加は0。領域数が符号なし64ビットを超えると `std::overflow_error`。

新しい直線上にある相異なる交点を正規化した有理座標で列挙し、交点数に1を足す。複数直線の共点や平行線にも対応。
入力数 $N$、異なる直線数 $U$ に対して時間 $O((N+U^2)\log(U+1))$。返却する増加列は $O(N)$、それを除く追加領域は $O(U)$。

空入力の時間・追加領域は定数。

## 適用例

「直線を1本ずつ引いたとき、平行・重複・3本以上の共点も含めて平面の領域を数える」。
