---
title: 自由に動かせる左右端の間に指定人数を収める最少単位変更費を求める
documentation_of: ../../daily/algorithm/EditableEndpointQuorum.hpp
---

二つの初期端点 $L,R$ と、参加者ごとの整数位置がある。どの参加者・端点も一回で左右に1動かせる。少なくとも $M$ 人の位置を最終の閉区間内に収めたい。 最少変更費と、参加者を動かさずにそれを達成する実現端点を返す。

## API

`editable_endpoint_quorum(left,right,positions,m)`。端点・位置は符号付き32ビット。$M>N$ は解なし。$M=0$ では区間を作る必要がなく、端点が逆でも変更費0。

~~~cpp
#include "daily/algorithm/EditableEndpointQuorum.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto z=editable_endpoint_quorum(8,3,{4,5,7,25},2); assert(z && z->cost==6);
}
~~~

## 正当性と計算量

ある参加者を外から最終区間へ動かすかわりに端点を広げて元位置を含めても費用は増えない。選んだ元位置の最小・最大を $l,h$ とすると最適端点は $\min(L,l)$ と $\max(R,h)$。$M$ 人が入る区間は位置順の連続する $M$ 人を含むので、そのすべての窓を試せばよい。

時間 $O(N\log N)$、空間 $O(N)$。
