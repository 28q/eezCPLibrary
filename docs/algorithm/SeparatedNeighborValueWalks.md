---
title: 隣り合う値が一定距離以上離れる列を末尾値別に数える
documentation_of: ../../daily/algorithm/SeparatedNeighborValueWalks.hpp
---

値域 $1$ から $M$、列長 $N$、最小間隔 $K$ が与えられる。連続する二要素の差の絶対値が $K$ 以上となる全列を、末尾値別に数える。

## API

`eez::daily::separated_neighbor_value_walks(length,values,gap,mod)`

値 $1$ から $M$ に対応する長さ $M$ の個数配列を、正の法で返す。 長さは 1 以上、値域サイズと最小間隔は非負 int。$K=0$ のとき同じ値を続けてもよい。

**計算量：** $O(NM)$ 時間、$O(M)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/SeparatedNeighborValueWalks.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert((separated_neighbor_value_walks(2,3,2,100)==std::vector<int>{1,0,1}));
}
~~~

## 成立する理由

次の末尾 $x$ に接続できる前の値は、$x-K$ 以下と $x+K$ 以上の二範囲。行ごとに累積和を取って各範囲を一度で足す。間隔がゼロなら全域一回だけを使う。

**関連問題：** [ABC253E](https://atcoder.jp/contests/abc253/tasks/abc253_e)
