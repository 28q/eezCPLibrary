---
title: 二列を点更新して全交差ペアの大きい方の総和を求める
documentation_of: ../../daily/algorithm/ChangingCrossPairMaximumSums.hpp
---

長さ $N,M$ の二列をすべて 0 で初期化し、指定列の一点を更新する。各更新直後の $\sum_{i,j}\max(A_i,B_j)$ を求める。

## API

`eez::daily::changing_cross_pair_maximum_sums(n,m,updates)`

時系列順の 64 ビット符号付き総和を返す。 更新は {side,index,value} で列番号と添字は 0 始まり、値は非負の int。総和が int64_t を超える場合は overflow_error。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N+M+Q\log(Q+1))$ 時間、$O(N+M+Q)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/ChangingCrossPairMaximumSums.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=changing_cross_pair_maximum_sums(2,1,{ {0,0,5},{1,0,3} }); assert(q[0]==5 && q[1]==8);
}
~~~

## 成立する理由

値 $x$ の交差寄与は、相手列の $x$ 未満の個数の $x$ 倍に、残りの総和を加えたもの。圧縮座標の二本の Fenwick 木で個数と和を管理し、変更点の旧寄与だけを新寄与に入れ替える。

**関連問題：** [JSC2021F](https://atcoder.jp/contests/jsc2021/tasks/jsc2021_f)
