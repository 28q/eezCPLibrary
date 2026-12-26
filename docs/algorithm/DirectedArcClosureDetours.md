---
title: 有向道路を各1本閉鎖したときの代替距離
documentation_of: ../../daily/algorithm/DirectedArcClosureDetours.hpp
---

## 問題

単位有向網で指定辺を一本ずつ取り除いた別々の問い合わせ。経路を全辺について再評価。

## API

`directed_arc_detours(n,arcs,s,t)` は各入力辺を 1 本だけ閉鎖した場合の距離。並行辺、自環に対応し、到達できない場合は `-1`。

## 計算量

元の最短路長を $L$ として時間 $O((L+1)(N+M))$、空間 $O(N+M)$。

## なぜ正しいか

ある一本の最短路を固定すると、その外の辺を閉鎖してもこの証人は残る。固定路の各辺だけについて、その辺 ID を無視する幅優先探索をやり直せば十分。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/DirectedArcClosureDetours.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<int,int>>e{{0,1},{0,1},{1,2}};
    assert((directed_arc_detours(3,e,0,2)==std::vector<int>{2,2,-1}));
}
~~~
{% endraw %}
