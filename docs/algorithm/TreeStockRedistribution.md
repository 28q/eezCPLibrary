---
title: 木の辺に沿う非負在庫の一括移送による指定分布一致の最少操作列
documentation_of: ../../daily/algorithm/TreeStockRedistribution.hpp
---

## 問題

木の各頂点の初期量と目標量から、在庫を超えない一括輸送による最少回数の移動列を返す。

## API

`tree_stock_redistribution(parent, initial, goal)`。各倉庫の在庫は `uint32_t`。`optional<vector<StockTreeMove>>` の各操作は `{from,to,quantity}`。隣接間の任意の正量を 1 回で移す。重み付き単位輸送費を求める `DynamicTreeTransport` とは目的量が異なる。

## 計算量

時間・空間とも $O(N)$。

## なぜ正しいか

辺を切った部分木の初期在庫合計と目標合計の差が、必ずその辺を通る正味量になる。差が非零の辺は少なくとも一度使わなければならない。まず余剰の部分木から上へ帰りがけ順に送る。次に不足の部分木へ上から下へ送る。この順なら各頂点は外部へ送る前に必要な分を受け取れるので、非零辺を各一回使う下界を達成できる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TreeStockRedistribution.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto r=tree_stock_redistribution({-1,0,0},{0,4,0},{1,1,2});
    assert(r && r->size()==2 && r->front().quantity==3);
}
~~~
{% endraw %}
