---
title: 二列の全添字対について min(a_i+b_j,P) の総和
documentation_of: ../../daily/algorithm/CappedMenuPairTotal.hpp
---

二群の非負価格から各一品を組にする。セット価格は二品の合計と定額上限 $P$ の小さい方。別の品なら価格が同じでも区別する。 全組のセット価格の合計を返す。

## API

`capped_menu_pair_total(a,b,cap)`。単価と上限は非負32ビット。正確な合計が64ビットに収まらない場合は例外。各群100万件以下。

~~~cpp
#include "daily/algorithm/CappedMenuPairTotal.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(capped_menu_pair_total({2,5},{1,4},6)==21);
}
~~~

## 正当性と計算量

両群をソートする。価格 $a$ が増えるほど $a+b\le P$ を満たす第二群の接頭辞は短くなる。接頭辞の個数と価格和を保持すれば、その部分は $a$ を足し、残りには上限を掛けて集計できる。

群サイズ $N,M$ に対し時間 $O(N\log N+M\log M)$、空間 $O(N+M)$。
