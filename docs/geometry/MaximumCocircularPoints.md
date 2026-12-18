---
title: 同じ円周上に乗る点の最大数と円の復元
documentation_of: ../../daily/geometry/MaximumCocircularPoints.hpp
---

## 問題

整数座標の点列に対して、円周上に乗る点の個数が最大になる円と、その上の入力番号を求める。
同じ座標に複数の入力番号がある場合も、すべて別々に数える。

## API

- `eez::daily::maximum_cocircular_points(points)`：`IntPoint` の列を渡す。`indices` は円周上にある0-indexed 入力番号の昇順。空入力なら `indices` も空。
- `circle` は円を表す `CocircularWitness{first,second,offset_numerator,offset_denominator}`。空入力のときだけ `nullopt`。
- 点番号 `first,second` の座標を $a,b$、$v=b-a$、有理数 $t=\texttt{offset\_numerator}/\texttt{offset\_denominator}$ とすると（分母は正、既約）、円の中心は $a+(v+t\operatorname{rot90}(v))/2$。半径は中心から $a$ までの距離。$\operatorname{rot90}$ は反時計回り90度回転。
- 座標が1種類だけなら番号はともに0で、中心 $a+(1,0)$、半径 $1$。異なる座標がちょうど2種類なら、その2点を直径の両端にした円を返す。解が複数ある場合の選択は未規定。各座標は $[-10^9,10^9]$、範囲外なら `invalid_argument`。

~~~cpp
#include "daily/geometry/MaximumCocircularPoints.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const IntPoint p[]{ {1,0},{0,1},{-1,0},{0,-1},{0,0},{1,0} };
    const auto r=maximum_cocircular_points(p);
    assert(r.circle && r.indices.size()==5);
}
~~~

## 計算量

異なる2点を固定し、それらと他の各点を通る円の中心を垂直二等分線上の有理数で表す。
中心が同じ候補をまとめ、座標の多重度を足す。

入力点数 $N$、異なる座標数 $U$ に対して時間 $O(N\log(N+1)+U^3\log(U+1))$、領域 $O(N+U)$。$U$ が小さい場合向け。
