---
title: 周期増分で剰余が増えるステップ数を求める
documentation_of: ../../daily/algorithm/PeriodicModularRiseIndex.hpp
---

周期 $D$ の増分列と法 $M$ が与えられる。初期値から増分を順に繰り返すとき、先頭 $N$ 項の隣接剰余が狭義に増える回数を求める。

## API

`eez::daily::PeriodicModularRiseIndex(steps,m).count(n,start)`

法を固定して周期を前処理し、開始値と長さの各問に定数時間で答える。 空の周期、$M\le0$、$N<0$ は invalid_argument。負の増分や負の開始値も標準剰余に直す。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 構築 $O(D)$ 時間・空間、照会 $O(1)$。

## 使用例

~~~cpp
#include "daily/algorithm/PeriodicModularRiseIndex.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    PeriodicModularRiseIndex f({3,1,4},2); assert(f.count(5,3)==1);
}
~~~

## 成立する理由

増分を $[0,M)$ に移すと、剰余が下がるのは境界をまたぐときだけで、一歩で二度はまたがない。ゼロ増分以外の歩数から境界をまたいだ回数を引く。

**関連問題：** [ABC156F](https://atcoder.jp/contests/abc156/tasks/abc156_f)
