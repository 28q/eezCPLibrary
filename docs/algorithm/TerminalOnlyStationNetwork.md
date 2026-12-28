---
title: 中継禁止駅をすべて葉にする最安の回線網を構成
documentation_of: ../../daily/algorithm/TerminalOnlyStationNetwork.hpp
---

## 問題

無向回線の候補と一部の中継禁止駅を与える。どの禁止駅も他駅間の連絡の中継にならないよう全体を結ぶ最小費用と採用辺を求める。

## API

`minimum(leaf,links)`。`leaf[v]` は 0/1。`Link{a,b,cost}` は非負コストの無向辺。指定頂点の次数を高々 1 とする。単頂点は費用 0。

## 計算量

時間 $O((N+M)\log(N+M))$、空間 $O(N+M)$。

## なぜ正しいか

3 頂点以上の木では葉同士は隣接しない。従って非指定頂点だけで最小全域木を作り、各指定頂点は非指定頂点への最安の一本で接続すれば十分。2 頂点の場合は両方が指定でも直接接続できる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TerminalOnlyStationNetwork.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using F=TerminalOnlyStationNetwork;
    auto a=F::minimum({0,0,1},{{0,1,8},{0,2,1},{1,2,2}});
    assert(a && a->cost==9);
}
~~~
{% endraw %}
