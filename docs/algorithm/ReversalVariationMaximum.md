---
title: 区間反転一回で隣接絶対差の和を最大化する
documentation_of: ../../daily/algorithm/ReversalVariationMaximum.hpp
---

整数列の一つの連続区間を逆順にするか、そのままにする。変更後の隣接要素の差の絶対値の総和を最大化する。

## API

`eez::daily::reversal_variation_maximum(a)`

最大の総和と反転する半開区間を返す。同点は (l,r) が辞書順で最小のもの。 何も変えなくてよいときは空区間 [0,0)。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間、$O(1)$ 追加空間。

## 使用例

~~~cpp
#include "daily/algorithm/ReversalVariationMaximum.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=reversal_variation_maximum({2,3,1,5,4}); assert(q.variation==10);
}
~~~

## 成立する理由

反転の内側の辺は向きが変わっても重みが同じ。両境界の古い辺を $(a,b),(c,d)$ とすると、新コストは $|a-c|+|b-d|$。二つの符号を固定した四通りごとに左辺側の最大寄与を保持し、片端だけの反転も調べる。

**関連問題：** [LC1330](https://leetcode.com/problems/reverse-subarray-to-maximize-array-value/)
