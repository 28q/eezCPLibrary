---
title: 同値連結成分の二値反転による木全体同値化の最少回数
documentation_of: ../../daily/algorithm/MonochromeTreeFloodFlips.hpp
---

## 問題

白黒の木に対し、単色連結成分を選んで色を反転する操作の最少回数を求める。

## API

`monochrome_tree_flood_flips(parent, color)`。頂点色は 0/1。移動位置は毎回自由。

## 計算量

時間・空間ともに $O(N)$。

## なぜ正しいか

同色辺を縮約した木の直径を $D$ とする。直径路上の色境界は一度に高々二つ消えるので $\lceil D/2\rceil$ 手以上。中心成分を反転し続けると 1 手で隣接成分をすべて吸収し、半径回で完了する。実装は異色辺を 1、同色辺を 0 とした重み付き直径を木 DP で得る。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/MonochromeTreeFloodFlips.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(monochrome_tree_flood_flips({-1,0,1,2},{0,1,0,1})==2);
}
~~~
{% endraw %}
