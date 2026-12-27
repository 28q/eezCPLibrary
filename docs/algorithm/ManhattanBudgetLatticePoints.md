---
title: 複数の焦点へのマンハッタン距離和が予算内となる格子点を数える
documentation_of: ../../daily/algorithm/ManhattanBudgetLatticePoints.hpp
---

整数座標の点列と距離予算 D に対し、全ての点へのマンハッタン距離の総和が D 以下となる格子点の個数を求める。

## API

`manhattan_budget_lattice_points(points,d,axis_cap=5000000)`。点は一個以上、予算は0以上10¹²以下。各軸が探索上限を超えたら例外。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ManhattanBudgetLatticePoints.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(manhattan_budget_lattice_points({{0,0}},2)==13);
}
~~~
{% endraw %}

## 正当性

距離和は二軸に分離できる。一次元の和は中央値で最小で、隣の座標では左右の点数だけで差分更新できる。許容範囲内の各座標の費用を集め、二軸の費用をソートして総和が予算内の組を数える。

## 計算量・制約

入力点数 $N$、二軸で実際に列挙する費用数の合計 $K$ として時間 $O(N\log N+K\log(K+1))$、空間 $O(N+K)$。
