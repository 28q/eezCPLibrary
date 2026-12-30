---
title: 各区間長を二種の長さの有限個数で覆う最小費用
documentation_of: ../../daily/algorithm/TwoQuotaSensorCover.hpp
---

区間長の列と、2種類それぞれの長さ・単価・使用個数上限が与えられる。各個体を1区間だけに割り当て、全ての区間を覆う最小費用を求める。

## API

`eez::daily::two_quota_sensor_cover(lengths,first,second)`

最少費用と各種の使用数を返す。不可能なら nullopt。区間内の超過被覆は許す。 各機種は {長さ,費用,在庫}。長さは正、費用・在庫・各区間長は非負 int。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N(K+1)^2)$ 時間、$O(K+1)$ 空間（$K$ は小さい方の在庫）。

## 使用例

~~~cpp
#include "daily/algorithm/TwoQuotaSensorCover.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=two_quota_sensor_cover({3,4},{2,3,2},{3,4,2}); assert(p && p->cost==10);
}
~~~

## 成立する理由

一方の機種の総使用数を固定し、もう一方の最少必要数のみを保存する。区間ごとの一方の配備数を列挙すれば、足りない長さを満たす他方の台数は切り上げで一意に決まる。

**関連問題：** [ABC325F](https://atcoder.jp/contests/abc325/tasks/abc325_f)
