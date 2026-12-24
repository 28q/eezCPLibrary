---
title: 壁の撤去上限付きで最短路を求める
documentation_of: ../../daily/algorithm/BreachBudgetGridRoute.hpp
---

上下左右に進む二値盤面で、壁を高々 $K$ セル撤去してよい。二つの床セル間の最少歩数と撤去すべき壁を求める。

## API

`breach_budget_grid_route(p,s,t,k)`（名前空間 `eez::daily::board`）

`0` が床、`1` が壁。`optional<BreachRoute>` の `path,removed` は最短経路と撤去位置。始終点は床でなければならない。撤去回数ではなく歩数を最小化する。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/BreachBudgetGridRoute.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto v=breach_budget_grid_route({"010"},{0,0},{0,2},1);
    assert(v && v->removed.size()==1 && v->path.size()==3);
}
~~~
{% endraw %}

## 判定の根拠

撤去後の最短経路は単純にできるので、壁セルへの進入ごとに予算を一減らすモデルで最短歩数は変わらない。幅優先探索で同じセルに同じか多くの残予算で、同じか短い距離で着いた状態は後着状態を支配する。

## 計算量と契約

$N=HW$。予算正なら最悪時間・空間 $O(N\min(K,N))$、予算零なら $O(N)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
