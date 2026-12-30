---
title: 点更新付き min_i(p[i]+|i−j|) と最小化位置
documentation_of: ../../daily/algorithm/LineDeliveryPriceUpdates.hpp
---

列の各位置に店舗がある。価格を一点ずつ変更しつつ、指定位置 $j$ への価格 $p_i+|i-j|$ が最小となる店舗を求める。

## API

`eez::daily::LineDeliveryPriceUpdates(a); set(i, price); cheapest(j)`

最安額と店舗の 0 始まりの添字。同点なら左の店。 価格は符号付き int。空の店舗列は構築できるが、有効な照会位置はない。無効添字は `out_of_range`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 構築時間・領域 $O(N)$、一点更新・照会 $O(\log N)$。

## 使用例

~~~cpp
#include "daily/algorithm/LineDeliveryPriceUpdates.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    LineDeliveryPriceUpdates p({7,2,8}); assert(p.cheapest(0).first==3); p.set(0,1); assert(p.cheapest(0).second==0);
}
~~~

## 成立する理由

左の店舗では $p_i-i+j$、右では $p_i+i-j$ になる。両形の最小値と添字をセグメント木に持ち、$j$ を境に左右から一回ずつ区間最小を集める。金額と添字の辞書順で同額時の規則を保てる。

**関連問題：** [CSES 2206](https://cses.fi/problemset/task/2206/)
