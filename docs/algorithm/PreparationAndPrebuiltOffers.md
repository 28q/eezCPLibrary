---
title: 単価時間の変更と完成品の先取りを一つずつ選び、必要な製作時間を最小化する
documentation_of: ../../daily/algorithm/PreparationAndPrebuiltOffers.hpp
---

同じ品を $N$ 個製作する。予算を使って、一個あたりの製作時間を変更する券と、完成品を一括で受け取る券をそれぞれ高々一枚購入できる。 必要個数がそろうまでの最小時間と使用した二種類の券番号を返す。

## API

`preparation_and_prebuilt_offers(n,unit,speed,stock,budget)`。各券は(価格,変更後時間または完成品数)。数値は非負32ビット。券を使わない成分は空。

~~~cpp
#include "daily/algorithm/PreparationAndPrebuiltOffers.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint32_t>> s{ {4,2} },b{ {3,3} }; assert(preparation_and_prebuilt_offers(5,10,s,b,7).time==4);
}
~~~

## 正当性と計算量

速度券を固定すれば、残予算で受け取れる完成品数を最大化すればよい。即納券を価格で整列し、接頭辞最大の品数を持つ券を二分探索で取り出す。速度券なしも含め比較する。

速度券 $A$ 枚、即納券 $B$ 枚で時間 $O((A+B)\log(B+2))$、空間 $O(B)$。
