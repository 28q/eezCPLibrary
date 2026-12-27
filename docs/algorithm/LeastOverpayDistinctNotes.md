---
title: 各紙幣を一度だけ使い、価格以上の最小支払額とその最少枚数を求める
documentation_of: ../../daily/algorithm/LeastOverpayDistinctNotes.hpp
---

正の額面の紙幣が一枚ずつ与えられる。お釣りは出ず、価格以上であれば購入できる。 支払額を最小化し、その額を実現する最少枚数を返す。不足なら解なし。

## API

`least_overpay_distinct_notes(notes,price)`。価格と額面は非負32ビット・正32ビット。DPが必要な支払額の上限200万、紙幣100万枚以下。

~~~cpp
#include "daily/algorithm/LeastOverpayDistinctNotes.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> v{500,1000,2000}; auto a=least_overpay_distinct_notes(v,1400); assert(a->amount==1500 && a->count==2);
}
~~~

## 正当性と計算量

価格以上の紙幣は単独で使う以外に最適となり得ない。それ未満の紙幣だけで払うなら、最適額から使用紙幣を一枚でも外すと価格未満となる。従って価格と最大片の和未満まで、金額を降順に走査する0/1 DPで枚数を最小化すればよい。

DP上限を $S$ として時間 $O(N(S+1))$、空間 $O(S)$。
