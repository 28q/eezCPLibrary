---
title: 多始点の最早到達時刻より前を通る経路の最遅出発時刻
documentation_of: ../../daily/algorithm/EscapeBeforeSpread.hpp
---

## 問題

無向グラフの発生源から毎時1辺ずつ火が広がる。歩行者も1辺1時間で進むとき、火より先に出口へ逃げられる最大の出発待ち時間と経路を求める。

## API

`escape_before_spread(n,edges,burning,source,exit)` は不可能・待機無制限・最大待ち時間と避難経路を返す。

途中頂点は到着が火と同時では不可、出口だけ同時可。出発まで始点に留まる。出口への経路があっても、時刻0から安全に出られなければ nullopt。無制限なら unbounded=true で delay は0の代表値。

## 計算量

$N,M$ は頂点数と無向辺数。 時間 $O((N+M)\log N)$、領域 $O(N+M)$。

## なぜ正しいか

全発生点からのBFSで各頂点の火の到着時刻を求める。出口から逆向きに、前の頂点を出られる最遅時刻を「次へ間に合う時刻」と「自身が燃える直前」の小さい方で更新する。遅い候補を優先すると確定値を下げずに経路を復元できる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/EscapeBeforeSpread.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<int,int>> e{ {0,1},{1,2},{3,4},{4,2}};std::vector<int> fire{3};
    auto p=escape_before_spread(5,e,fire,0,2);assert(p && !p->unbounded && p->delay==0);
}
~~~
{% endraw %}
