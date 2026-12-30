---
title: 値 1〜5 の有限多重集合を容量 1〜5 の枠へ割り当てる可否判定
documentation_of: ../../daily/algorithm/FiveClassBaggagePacking.hpp
---

重量1から5の荷物が各何個あり、容量1から5の運搬者が各何人いるかが与えられる。一人には容量以下の荷物を何個でも渡せる。 個数を展開せず、全荷物を割り振れるかを判定する。

## API

`five_class_baggage_packing(items,carriers)`。配列添字0が重量（容量）1、各個数 $10^{16}$ 以下。

~~~cpp
#include "daily/algorithm/FiveClassBaggagePacking.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(five_class_baggage_packing({0,1,1,0,0},{0,0,0,0,1}));
}
~~~

## 正当性と計算量

5は容量5にしか置けない。4はまず4、残りを5に置く方が、後で使える大きい空きを失わない。3は3を優先し、次は5を4より先に使うと、3を置いたあと2の空きも残せる。使える3が不足しない限り、これらの交換で2の置ける枠と残容量は減らない。あとは各残容量を2で割り切り捨てた個数の和で2を確認し、1は残り総容量だけで判定できる。

時間・空間 $O(1)$。
