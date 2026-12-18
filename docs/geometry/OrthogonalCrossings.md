---
title: 水平線分と垂直線分の交差数
documentation_of: ../../daily/geometry/OrthogonalCrossings.hpp
---

水平線分列と垂直線分列に対して、交差する組の総数と各線分が参加する組の個数を求める。

## API

- `HorizontalSegment{y,x0,x1}` と `VerticalSegment{x,y0,y1}` は閉線分。終点が逆順でもよく、長さ0も指定した向きの点として扱う。同一座標の点を水平側と垂直側に1つずつ指定すれば、その組を数える。
- `orthogonal_crossings(horizontal,vertical)`： `pairs` は総数（`std::uint64_t`、超過は `std::overflow_error`）。`by_horizontal` と `by_vertical` は各線分の交差相手数（`std::size_t`）を入力順に並べる。相手の番号や交点の座標は返さない。
- 端点の接触も含む。重複線分も別の入力として数え、同じ向きの線分同士の重なりは数えない。

座標は符号付き64ビット整数の全範囲。総本数 $N\ge2$ に対し $O(N\log N)$ 時間・$O(N)$ 空間。向きを入れ替えて2回掃引し、同一座標では開始・照会・終了の順で処理して端点を含める。
