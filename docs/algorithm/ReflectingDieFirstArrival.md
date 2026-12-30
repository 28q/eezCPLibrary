---
title: 右端反射の離散一様ランダムウォークの初到達確率（回数別）
documentation_of: ../../daily/algorithm/ReflectingDieFirstArrival.hpp
---

位置0から各回に 1,…,M の整数を一様に選び加算する。終点 N を超える移動は終点で反射する。各回数に初めて終点 N に到達する確率を求める。

## API

`eez::daily::reflecting_die_first_arrival(n,faces,k)`

第 0 手から第 $K$ 手までの初到達確率を法 998244353 で返す。累積すれば期限内成功確率。 $1\le M\le N$、$M$ は法の倍数でない。$K\ge0$。一手中に終点を通過するだけでは到達扱いにしない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(KN+\log M_0)$ 時間、$O(N+K)$ 空間（固定の法 $M_0=998244353$）。

## 使用例

~~~cpp
#include "daily/algorithm/ReflectingDieFirstArrival.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=reflecting_die_first_arrival(2,1,3); assert((q==std::vector<int>{0,0,1,0}));
}
~~~

## 成立する理由

未到達の各位置から、折返し前後の行先はそれぞれ一つの連続区間。二つの差分加算で遷移し、終点に止まった質量だけ次の状態から除く。

**関連問題：** [ABC275E](https://atcoder.jp/contests/abc275/tasks/abc275_e)
