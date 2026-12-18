---
title: 水平線分と垂直線分の交差数
documentation_of: ../../daily/geometry/OrthogonalCrossings.hpp
---

水平線分列と垂直線分列に対して、交差する組の総数と各線分が参加する組の個数を求める。

## API

- `HorizontalSegment{y,x0,x1}` と `VerticalSegment{x,y0,y1}` は閉線分。終点が逆順でもよく、長さ $0$ の線分も指定した向きの点として扱う。
- `orthogonal_crossings(horizontal,vertical)`： `pairs` は総数、 `by_horizontal`, `by_vertical` は入力順の本数。
- 端点の接触も含む。重複線分も別の入力として数え、同じ向きの線分同士の重なりは数えない。

座標は符号付き64ビット整数の全範囲。総本数 $N$ に対し $O(N\log N)$ 時間・$O(N)$ 空間。
