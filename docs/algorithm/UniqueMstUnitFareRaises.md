---
title: 最小全域木の総重みを変えない一意化のための最少辺重み増加
documentation_of: ../../daily/algorithm/UniqueMstUnitFareRaises.hpp
---

## 問題

連結な重み付き無向グラフの辺を一回につき一単位値上げする。最小全域木の総重みを変えずにそれを一意化する最少値上げと対象辺を求める。

## API

`plan(n,edges)` の `Edge{u,v,weight}` は0始まり。返値 `raise` の各辺を一回ずつ値上げする。連結性は必須。

## 計算量

辺数 \(M\)、頂点数 \(N\) として時間 \(O(M\log M+N)\)、空間 \(O(M+N)\)。

## なぜ正しいか

小さい重みで既に繋がった点を縮約する。同重みの非ループ辺のうち森に入らない辺が一つでも無値上げなら、同額交換で別の最小木が生じる。どの最小木を選んでも重み別の森の辺数は一定。森外の候補だけを一度ずつ上げれば、元の費用で残る木は選んだ一本だけになる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/UniqueMstUnitFareRaises.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using A=UniqueMstUnitFareRaises;
    auto p=A::plan(3,{{0,1,5},{1,2,5},{0,2,5}});
    assert(p.raise.size()==1 && p.tree.size()==2);
}
~~~
{% endraw %}
