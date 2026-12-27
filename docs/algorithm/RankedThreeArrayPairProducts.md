---
title: 三列から選ぶ三値の対積和を大きい順に選ぶ
documentation_of: ../../daily/algorithm/RankedThreeArrayPairProducts.hpp
---

非負整数列 $A,B,C$ から一要素ずつ選んだ三値を $x,y,z$ とする。得点 $xy+yz+zx$ が大きい順の $K$ 番目と、対応する三添字を求める。

## API

`eez::daily::ranked_three_array_pair_products(a,b,c,k)`

K は 1 始まり。同点は添字の組ごとに数え、同点内の順序は規定しない。 列の長さは異なってよい。0 または範囲外の順位は nullopt。得点は uint64_t。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 全入力長 $S$ として $O(S\log S+K\log(K+1))$ 時間、$O(S+K)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/RankedThreeArrayPairProducts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=ranked_three_array_pair_products({2,1},{3},{4},2); assert(q && q->value==19 && q->index[0]==1);
}
~~~

## 成立する理由

各列を降順にすると座標を増やした先の得点は増えない。優先度付きキューで最大候補を取り出す。二番目以降の軸を動かした後は前の軸を動かさない規則により、どの三添字も一度だけ生成される。

**関連問題：** [ABC391F](https://atcoder.jp/contests/abc391/tasks/abc391_f)
