---
title: 二列の指定接頭辞が同じ値集合を持つか厳密に判定する
documentation_of: ../../daily/algorithm/PrefixValueSetEquality.hpp
---

整数列 $A,B$ を固定し、$A$ の先頭 $x$ 項と $B$ の先頭 $y$ 項に現れる値の集合が等しいかを複数回判定する。

## API

`eez::daily::PrefixValueSetEquality(a,b)`

equal(x,y) は重複個数と出現順を無視する。ハッシュ衝突を仮定しない厳密判定。 二列の長さは異なってよい。どちらにも長さ 0 の接頭辞を指定できる。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 全長 $S$ に対して構築 $O(S\log S)$、照会 $O(1)$、空間 $O(S)$。

## 使用例

~~~cpp
#include "daily/algorithm/PrefixValueSetEquality.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    PrefixValueSetEquality q({4,5,4},{5,4}); assert(q.equal(3,2) && !q.equal(1,1));
}
~~~

## 成立する理由

$A$ の初出順に 1 から番号を振る。$A$ の接頭辞の集合は常に先頭 $d$ 番まで。$B$ 側の相異数と最大番号がともに $d$ ならちょうど同じ集合である。未登場値にはすべて範囲外の番を与える。

**関連問題：** [ABC250E](https://atcoder.jp/contests/abc250/tasks/abc250_e)
