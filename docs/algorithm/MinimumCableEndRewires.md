---
title: 既設ケーブルの片端を最少回つなぎ替えて全体を連結する
documentation_of: ../../daily/algorithm/MinimumCableEndRewires.hpp
---

## 問題

無向ケーブルのどちらか一端を任意の新しい頂点へつなぎ替える操作で全体を連結し、最短の操作列を返す。

## API

`minimum_cable_end_rewires(n, cables)` は `optional<vector<CableEndRewire>>`。各操作は `{edge,old_end,new_end}`（入力順の辺 ID）。自己ループや多重辺を許す。空グラフは操作 0 回。

## 計算量

$N$ 頂点、$M$ 本に対して時間 $O((N+M)\alpha(N))$、空間 $O(N+M)$。

## なぜ正しいか

初期の連結成分数を $C$ とすると一手で減らせるのは高々一つ。各成分の全域木以外の辺は取り外しても成分が割れない。余剰辺を持つ成分同士から先に統合して在庫を共有し、その後に残りの成分を結ぶ。余剰が $C-1$ 本以上なら下界を達成し、足りなければ最終グラフの辺数自体が不足する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/MinimumCableEndRewires.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto p=minimum_cable_end_rewires(3,{{0,1},{0,1}});
    assert(p && p->size()==1 && (*p)[0].new_end==2);
}
~~~
{% endraw %}
