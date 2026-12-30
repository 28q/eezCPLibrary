---
title: 他経路の辺通過時間帯に進入禁止となる最早到達路
documentation_of: ../../daily/algorithm/ConvoyEntryBlackoutJourney.hpp
---

## 問題

先行車の通過順と道路の所要時間が与えられる。先行車が道路内にいる間だけ新規進入できず、既に入った車は進める。指定時刻発の最短所要時間を求める。

## API

`elapsed(n,roads,convoy,s,t,start)`。`Road{u,v,minutes}` は正の所要時間の双方向道路。`convoy` は 0 時発の先行便が通る辺番号列（同一辺は一回）。切れた行程は不可。`start` は非負 32 ビット整数。

## 計算量

時間 $O((N+M)\log(N+M)+L)$、空間 $O(N+M)$。

## なぜ正しいか

通行時間を $w$、先行便の区間を $[a,b)$ とする。入場時刻が区間内なら $b+w$、そうでなければ入場時刻に $w$ を足した時刻が最早到着である。この関数は非減少なので時刻をラベルとするダイクストラ法が使える。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ConvoyEntryBlackoutJourney.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using G=ConvoyEntryBlackoutJourney;
    assert(G::elapsed(3,{{0,1,4},{1,2,2}},{0,1},0,2,1)==9);
}
~~~
{% endraw %}
