---
title: 値が閾値未満のセルだけを歩けるときの到達数を各閾値で求める
documentation_of: ../../daily/algorithm/ThresholdFloodProfile.hpp
---

値付き盤と始点に対し、指定閾値より小さいセルだけを4近傍移動して初訪問できるセル数を求める。閾値を変える複数回の問い合わせに対応する。

## API

`ThresholdFloodProfile p(a,start); p.count_below(k)`。閾値は int64。盤の値は負でもよい。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ThresholdFloodProfile.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    ThresholdFloodProfile p({{2,6},{1,5}},{0,0});
    assert(p.count_below(5)==2 && p.count_below(6)==3);
}
~~~
{% endraw %}

## 正当性

到達済み領域と接する未採用セルを値の小さい順に取り出す。現在までに取り出した値の最大がその地点への経路に必要なボトルネックで、次に取り出す前に残る経路はいずれも境界を少なくとも1回越える。従って記録した非減少の必要値列に対して二分探索できる。

## 計算量・制約

$S=HW$ として前処理時間 $O(S\log S)$、領域 $O(S)$、1問 $O(\log S)$。
