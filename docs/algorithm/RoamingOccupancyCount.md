---
title: 一部屋一人からちょうど指定回数移動した後の占有数ベクトルを数える
documentation_of: ../../daily/algorithm/RoamingOccupancyCount.hpp
---

番号付きの $N$ 部屋に一人ずついる。一手で一人を別の任意の部屋に移す。人の名前は最後に区別しない。 ちょうど $K$ 手後の相異なる占有数ベクトルの個数を法1000000007で返す。

## API

`roaming_occupancy_count(n,k)`。部屋数1〜20万、手数は非負64ビット。

~~~cpp
#include "daily/algorithm/RoamingOccupancyCount.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(roaming_occupancy_count(3,2)==10 && roaming_occupancy_count(3,1)==6);
}
~~~

## 正当性と計算量

空室が $d$ のベクトルへの最少手数は $d$。空室を選び、残る部屋へ人数を正に配って $\binom Nd\binom{N-1}d$ 通り。3室以上では非零手の一移動を第三の部屋経由に置き換えて一手延ばせ、二手往復も使える。初期状態には二手・三手の周回があり、一手だけは戻れない。2室では移動数の偶奇で状態が決まる。

時間・空間 $O(N)$。
