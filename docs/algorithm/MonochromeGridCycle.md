---
title: 同じ色の升目だけを順に歩いて一周できるか
documentation_of: ../../daily/algorithm/MonochromeGridCycle.hpp
---

文字色の長方形盤で、四近傍の同色セルだけを使い、4個以上の異なるセルで単純閉路を作れるか求める。可能なら一周の順序を返す。

## API

`monochrome_grid_cycle(g)`。任意の1バイト文字が色。空盤には閉路なし。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/MonochromeGridCycle.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto a=monochrome_grid_cycle({"aa","aa"});
    assert(a&&a->size()==5);
}
~~~
{% endraw %}

## 正当性

各同色成分の探索木を構築する。木辺でない同色辺があれば両端から親をたどって合流点を探す。木の一意な単純路とその辺は閉路を形成し、格子は二部かつ多重辺なしなので長さは4以上である。

## 計算量・制約

時間・領域 $O(HW)$。幅0では行検査 $O(H)$。
