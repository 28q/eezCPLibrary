---
title: 根への無料帰還回数に上限のある木の全頂点訪問最少移動
documentation_of: ../../daily/algorithm/RootReturnBudgetFullTreeTour.hpp
---

## 問題

木の根から全駅を訪問する。隣の駅への移動は一手、任意の駅から根への帰還が高々 K 回だけ無料のとき、任意の駅で終了する最短の総歩数を求める。

## API

`RootReturnBudgetFullTreeTour(parent)` を一度構築。`steps(k)` は無料帰還を高々 `k` 回使うときの歩数。終了駅は自由。`k=0` も一駅だけの木も可。

## 計算量

構築 $O(N\log N)$、各照会 $O(1)$、空間 $O(N)$。

## なぜ正しいか

根から始まる行程を $k+1$ 本以下に分ける。ある親辺の下に終着点が $j$ 個あれば辺の必要歩数は $j>0$ のとき $j$、$j=0$ なら往復の 2。DFS で未選択枝を往復して達成できる。従って終着点を一つ増やす辺ごとの節約は初回 $+1$、以降 $-1$。各部分木の節約の限界値を降順に併合すると、上の辺では最大の一件だけ $+1$、他は $-1$ で順序は保たれる。各頂点で一番深い葉へ続く子を重く選ぶと、葉が最大の一件でなくなる位置は軽い辺の親。根の重経路の葉の利得は深さ、軽い子の重経路の葉はその深さから分岐親の深さの二倍を引いた値になる。正の上位 $k+1$ 件を取ればよい。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/RootReturnBudgetFullTreeTour.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::vector<int> p{-1,0,0};
    RootReturnBudgetFullTreeTour plan(p);
    assert(plan.steps(0)==3 && plan.steps(1)==2);
}
~~~
{% endraw %}
