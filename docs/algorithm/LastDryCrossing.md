---
title: 浸水後も上下を渡れる最後の時点を求める
documentation_of: ../../daily/algorithm/LastDryCrossing.hpp
---

最初はすべて陸の長方形と、順番に浸水するセルが与えられる。上から下へ四近傍で渡れる最後の操作接頭辞と、その時点での渡り方を求める。

## API

`last_dry_crossing(h,w,flood)`（名前空間 `eez::daily::board`）

`DryCrossing{prefix,path}`。`prefix` は適用した操作の個数。重複して同じ座標に浸水が指定されてもよい。双方の辺は正、盤外操作は不正。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/LastDryCrossing.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto v=last_dry_crossing(2,2,{{0,0},{0,1}});
    assert(v.prefix==1 && v.path.size()==2);
}
~~~
{% endraw %}

## 判定の根拠

全操作後の乾いたセルを用意し、逆順に浸水を取り消す。各座標の最初の浸水を取り消したときだけ乾かせばよい。上端・下端の仮想頂点を結べる最初の逆向き状態が求める最後の前向き時点。そこから乾いたセルで BFS を行い、実際の道を復元する。

## 計算量と契約

$N=HW$、操作数 $K$。時間 $O((N+K)\alpha(N))$、空間 $O(N+K)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
