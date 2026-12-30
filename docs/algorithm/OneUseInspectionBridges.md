---
title: 指定辺を各一度、他辺を任意回通る歩道の構成
documentation_of: ../../daily/algorithm/OneUseInspectionBridges.hpp
---

## 問題

指定された無向道路はちょうど一度、その他は自由に反復して使ってよい。両端を任意に選ぶ歩道が可能か。

## API

`one_use_inspection_bridges(n,roads,marked)` は指定した道路 ID をちょうど一度使う証人を圧縮して返す。各 `(id,reversed)` の真は入力と逆向き。非指定道路は間を自由に移動するため出力しない。指定 ID は重複不可。

## 計算量

時間 $O((N+M)\alpha(N))$、空間 $O(N+M)$。

## なぜ正しいか

非指定辺を縮約すると、その連結成分内は自由に移動できる。指定道路だけを残した多重グラフで各辺を一度使う歩道があることと同値。奇数次数が 0 または 2 で、辺のある頂点が連結なら Euler 路で実現する。縮約自己ループや多重辺も区別する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/OneUseInspectionBridges.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<int,int>> e{{0,1},{1,2},{2,0}};std::vector<int> mark{0,2};
    auto path=one_use_inspection_bridges(3,e,mark);assert(path && path->size()==2);
}
~~~
{% endraw %}
