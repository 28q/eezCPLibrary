---
title: 割った氷に戻らず歩ける最大マス数を求める
documentation_of: ../../daily/algorithm/LongestThinIceTrail.hpp
---

四近傍でつながる薄氷のどこからでも出発できる。一度踏んだマスには二度と戻れない。何マスを続けて踏めるかの最大値を求める。

## API

`longest_thin_ice_trail(ice, max_prefixes=2000000)`。1は氷。残り0件という結果を探索打切りに流用しない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/LongestThinIceTrail.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(longest_thin_ice_trail({"11","10"})==3);
}
~~~
{% endraw %}

## 正当性

全ての開始マスから未訪問の隣を選ぶ全単純路を列挙する。スタックから戻ると現在のマスは再使用可能になるため、経路間の印は混ざらない。

## 計算量・制約

実際の単純路の接頭辞数を $P$ として時間 $O(HW+P)$、空間 $O(HW)$。最悪は指数的であり、呼出側が探索件数の上限を指定できる。
