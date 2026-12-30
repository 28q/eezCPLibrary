---
title: 固定周期の再送と最短路往復時間による全通信終了時刻
documentation_of: ../../daily/algorithm/ResendingNetworkIdleTime.hpp
---

## 問題

各サーバーが中央へ送信し、初返信まで指定の周期で再送する。等速最短路で往復した全通信が消える最初の整数時刻を求める。

## API

`resending_network_idle_time(n, edges, patience)`。中央は 0。初期時刻に他の全頂点から送信し、初返信の到着と再送が同時なら再送しない。連結が必要。

## 計算量

時間・空間ともに $O(N+M)$。

## なぜ正しいか

辺は単位時間なので BFS 距離の二倍が初返信時刻 $R$。最後の再送は $R$ 未満で最大の周期の倍数、その返信が到着した次の整数時刻がその頂点に対する静止時刻。最大を取る。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ResendingNetworkIdleTime.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(resending_network_idle_time(3,{{0,1},{1,2}},{0,2,1})==8);
}
~~~
{% endraw %}
