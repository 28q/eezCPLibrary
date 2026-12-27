---
title: 歩幅の集合を区間で指定して各位置への経路数を数える
documentation_of: ../../daily/algorithm/IntervalStepWalkCounts.hpp
---

許可する正の整数歩幅が閉区間の和集合で与えられる。位置 0 から右向きに進み、各位置 $i$ に着く歩幅列の個数を求める。

## API

`eez::daily::interval_step_walk_counts(n,ranges,mod=998244353)`

位置 $0,\ldots,N-1$ への経路数を法 $M$ で返す。重なる区間は一度だけ数える。 $N\ge0,M>0$。歩幅区間の端は正で左端以下に右端を置かない。位置 0 の空経路を含む。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $K$ 区間の併合が $O(K\log K)$、併合後 $J$ 区間の DP が $O(N(J+1))$ 時間。空間 $O(N+K)$。

## 使用例

~~~cpp
#include "daily/algorithm/IntervalStepWalkCounts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto v=interval_step_walk_counts(5,{ {1,1},{3,4} }); assert(v.back()==4);
}
~~~

## 成立する理由

最後の歩幅を一つ固定すると遷移元は連続範囲になる。到達数の累積和で区間ごとの寄与を定数時間で加える。重複歩幅は先に併合する。

**関連問題：** [ABC179D](https://atcoder.jp/contests/abc179/tasks/abc179_d)
