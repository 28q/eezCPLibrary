---
title: 同じ文字の床への転移を使う最短歩数
documentation_of: ../../daily/algorithm/LetterTeleportRoute.hpp
---

壁のない隣接マスへ歩くか、同じ小文字の任意の床に転移する操作を各1手として、指定始点から終点までの最少手数を求める。

## API

`letter_teleport_route(g,start,goal)`。盤面は床 `.`、壁 `#`、英小文字。始点・終点は壁以外。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/LetterTeleportRoute.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(letter_teleport_route({".a#a."},{0,0},{0,4})==3);
}
~~~
{% endraw %}

## 正当性

小文字の床は文字ごとにコスト1の完全グラフを作る。BFSでその文字を最初に取り出した床は、その文字の中で距離最小。他の床から同じ完全グラフを再展開しても距離は改善しない。

## 計算量・制約

時間・領域 $O(HW)$。縦横正、セル数は $2^{31}-2$ 以下。
