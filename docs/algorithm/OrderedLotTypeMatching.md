---
title: 種類と個数でまとめた二本の出荷列を順に突き合わせ、同種の対を最多にする
documentation_of: ../../daily/algorithm/OrderedLotTypeMatching.hpp
---

二本の列の各ロットには種類と個数がある。一部を捨てられるが並び替えはできず、同じ種類の品どうしを一対にする。 作れる対の最大個数を、ロットを個品へ展開せず返す。

## API

`ordered_lot_type_matches(a,b)`。種類は任意の符号付き32ビット整数。片側120ロット以下、各ロット最大 $10^{14}$ 個。

~~~cpp
#include "daily/algorithm/OrderedLotTypeMatching.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<TypedShipmentLot> a{ {3,2},{1,7},{4,2} },b{ {5,2} }; assert(ordered_lot_type_matches(a,b)==5);
}
~~~

## 正当性と計算量

接頭辞DPで末尾ロットを片方捨てるか、両端が同種のとき最後に続けて対にする同種品群の開始境界二つを列挙する。境界以後のその種類の小さい方の個数だけを対にできる。最適解の最後の同種連続部分以前のロットはこの接頭辞DPに含まれる。最後の群とその直前は別種類なので境界はロットの切れ目に置ける。

ロット数 $N,M$ に対し時間 $O(N^2M^2)$、空間 $O(NM)$。
