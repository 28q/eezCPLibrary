---
title: 三指定頂点に対する中間頂点を経由する単純路の存在判定
documentation_of: ../../daily/algorithm/SimpleTripViaOneRequiredStation.hpp
---

## 問題

無向網に異なる三駅が与えられる。第一駅から第三駅へ、途中で第二駅を通り、どの駅も二度通らない行程の存在を求める。

## API

`exists(n,edges,a,b,c)`。始点、中間点、終点は相異なる頂点。無向の 0 始まり辺を指定する。

## 計算量

時間・空間 $O(N+M)$。必要なフローは 2 のみ。

## なぜ正しいか

求める路は中間駅から始・終点への二本の、内部頂点を共有しない経路に分解できる。各頂点を容量1で分割し、中間駅の出口から流す。両端から終端へ各1の辺を張り、二単位を送れれば逆に二本を連結して単純路にできる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SimpleTripViaOneRequiredStation.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(!SimpleTripViaOneRequiredStation::exists(4,{{0,1},{0,2},{0,3}},1,2,3));
}
~~~
{% endraw %}
