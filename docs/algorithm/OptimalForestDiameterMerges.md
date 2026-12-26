---
title: 森の成分どうしを最善の橋で順に結んだ後の直径を答える
documentation_of: ../../daily/algorithm/OptimalForestDiameterMerges.hpp
---

## 問題

初期の森に対し、指定した二成分から一本ずつ端点を選んで統合したあとの直径が最小になるよう結び、成分直径をオンラインで問う。

## API

`OptimalForestDiameterMerges(n, initial_edges)` は森を初期化。`.merge_regions(a,b)` は両成分を直径最小で統合して新直径を返す。同じ成分なら無変更。`.diameter(v)` で照会。追加辺の具体的な端点は保存しない。

## 計算量

前処理 $O((N+M)\alpha(N))$、各操作は償却 $O(\alpha(N))$、空間 $O(N+M)$。

## なぜ正しいか

木の半径は直径 $D$ の切り上げ半分。二木を一辺で結んだ直径は、元の二直径と両半径の和に 1 を足した値の最大以上である。各木の中心同士を結べば同じ値で実現する。初期直径を各成分の二回の BFS で得れば、その後は Union-Find に直径だけ保存すれば十分。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/OptimalForestDiameterMerges.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    OptimalForestDiameterMerges r(5,{{0,1},{2,3}});
    assert(r.merge_regions(0,2)==3 && r.merge_regions(0,4)==3 && r.diameter(4)==3);
}
~~~
{% endraw %}
