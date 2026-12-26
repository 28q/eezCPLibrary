---
title: 一線で切った2領域を連結のまま高々1セルだけ割り引き等和にする
documentation_of: ../../daily/algorithm/BalancedCutWithDiscount.hpp
---

正整数盤を横または縦の直線1本で非空の二区画に分ける。合計が異なるとき、一方のセル1個を除外して残りを空にせず辺連結に保ちつつ等和にできるか判定する。

## API

`balanced_cut_with_discount(a)`。返却の horizontal は水平切断、boundary は後半最初の行／列の0始まり番号。値は正。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/BalancedCutWithDiscount.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=balanced_cut_with_discount({{1,2},{3,4}});
    assert(v && v->discount.has_value());
}
~~~
{% endraw %}

## 正当性

差額に一致する値は重い側にしか求められない。縦横とも2以上の長方形は任意の1セル削除で連結を保つ。幅1の帯では両端だけが削除可能。各値の候補盤内位置を走査方向の先頭・末尾で保持すれば区画内の存在を判定できる。

## 計算量・制約

$S=HW$、異なる値数 $D$ として時間 $O(S\log(D+1))$、領域 $O(D)$。
