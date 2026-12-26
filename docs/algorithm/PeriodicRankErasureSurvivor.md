---
title: 順位の倍数を何度も同時消去した後の元位置
documentation_of: ../../daily/algorithm/PeriodicRankErasureSurvivor.hpp
---

長さ $N$ の列から、現在の1始まり順位が $D$ の倍数の要素を同時に消す。この操作を $R$ 回行った後、指定順位に残る要素の元位置を求める。

## API

`eez::daily::periodic_rank_erasure_survivor(n,divisor,rounds,rank)`

引数と返す位置は0始まり。残数不足で nullopt。 長さ・回数・位置は uint64_t。$D=1$ で一回でも消去すると空になる。$D=0$ は無効。

**計算量：** $O(1+\min(R,\sqrt N\log N))$ 時間、$O(1)$ 空間（$N\ge2$。それ未満は定数時間）。

## 使用例

~~~cpp
#include "daily/algorithm/PeriodicRankErasureSurvivor.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(periodic_rank_erasure_survivor(30,3,2,4)==9);
}
~~~

## 成立する理由

一回さかのぼると、0始まり位置 $z$ は $z+\lfloor z/(D-1)\rfloor$ に移る。商が変わらない複数回を一括して進める。$D-1\ge\sqrt N$ なら商の種類は高々平方根個。小さい場合は、商が $D-1$ を超えるまで高々 $D-1$ 区間、その後は倍率が $1+\Omega(1/D)$ となる。

**関連問題：** [CF2169D2](https://codeforces.com/contest/2169/problem/D2)
