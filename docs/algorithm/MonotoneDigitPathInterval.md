---
title: 数字を盤に並べたとき指定経路が非減少になる区間内の整数を数える
documentation_of: ../../daily/algorithm/MonotoneDigitPathInterval.hpp
---

非負整数を先頭0埋めした16桁を行優先で4×4に並べ、指定した右3歩・下3歩の経路で数字を読む。入力区間[L,R]のうち、その7桁が非減少になる整数を数える。

## API

`monotone_digit_path_interval(lo,hi,moves)`。0≤L≤R<10¹⁶。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/MonotoneDigitPathInterval.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(monotone_digit_path_interval(0,19,"RRRDDD")==20);
}
~~~
{% endraw %}

## 正当性

経路が通る行優先添字は単調増加するので、数字を上位桁から処理できる。上限との一致・未満と直前の選択数字を状態に持ち、経路外の桁は自由、経路上の桁は前の数字以上だけを許す。二つの累計の差で閉区間を得る。

## 計算量・制約

桁数を $D=16$ として時間 $O(10^2 D)$、補助空間 $O(D+10)$。
