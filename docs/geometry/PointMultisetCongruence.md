---
title: 点の多重集合の合同判定
documentation_of: ../../daily/geometry/PointMultisetCongruence.hpp
---

## 問題

平面上の2つの整数点列に対して、順序を無視し、回転と平行移動で一致するかを判定する。同座標の点の個数も一致条件に含める。鏡映を許す場合にも対応する。

## API

- `point_multiset_congruence(source,target,allow_reflection=false)`：`IntPoint` の列を2つ渡す。一致しない場合は `nullopt`。同じ長さの場合、絶対値 $10^9$ を超える座標があれば `std::out_of_range`。長さが異なる場合は座標を検査せず `nullopt`。
- 結果の `source_anchor,target_anchor` は写り合う基準点、`source_axis,target_axis` は写り合う同じ長さの非零ベクトル。
- `reflected` が真なら軸と直交する成分の符号を反転する。空同士と1座標しかない場合は軸として $(1,0)$ を返す。

写像を再利用する場合、基準点を $a,b$、軸を $u,v$、$v$ を反時計回りに90度回したベクトルを $v^\perp$ とする。
点 $p$ の像は $b+\big((u\cdot(p-a))v+\varepsilon\det(u,p-a)v^\perp\big)/(u\cdot u)$。
$\varepsilon$ は鏡映なしなら $1$、ありなら $-1$。式の分子まで整数で計算するなら、64ビットを超える中間積に注意する。

~~~cpp
#include "daily/geometry/PointMultisetCongruence.hpp"
#include <cassert>
int main() {
    const eez::daily::IntPoint a[] = { {0,0}, {0,1}, {1,0} };
    const eez::daily::IntPoint b[] = { {2,0}, {3,0}, {3,1} };
    assert(eez::daily::point_multiset_congruence(a,b));
}
~~~

## 計算量

各列の長さ $N$、1列にある異なる点の個数の最大値 $U$ に対し、
時間 $O(N\log N+U^2\log(U+1))$、追加領域 $O(N)$。

最初の点集合の直径を1本選び、もう片方の直径を候補として、各点の内積・外積・多重度の組を照合する。平面の異なる $U$ 点の直径対は[高々 $U$ 組](https://www.renyi.hu/~pach/publications/beginnings020713.pdf)。浮動小数点は使わない。
