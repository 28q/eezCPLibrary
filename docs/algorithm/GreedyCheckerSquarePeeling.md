---
title: 最大市松部分正方形の辞書順反復切り出し
documentation_of: ../../daily/algorithm/GreedyCheckerSquarePeeling.hpp
---

二値盤から利用可能な最大の市松模様の正方形を順に切り取る。同じ辺長なら左上の行、列の順に小さいものを優先する。全切り出しの順序を求める。

## API

`greedy_checker_square_peeling(bits)`。全セルをちょうど一度使用する。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/GreedyCheckerSquarePeeling.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=greedy_checker_square_peeling({"010","101"}); assert(p.size()==3 && p.front().size==2);
}
~~~
{% endraw %}

## 正当性

各左上位置からの最大辺長をヒープに置く。辺長 d の正方形の除去時、他の候補の辺長も d 以下なので、左上が除去位置から各軸で d 未満しか離れていないものだけが変わる。それらを除去域の上または左に収まる長さへ縮める。各更新域の面積は O(d²)、切り出した d² の和は盤面積。

## 計算量・制約

時間 $O(HW\log(HW+1))$、空間 $O(HW)$。
