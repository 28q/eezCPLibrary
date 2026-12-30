---
title: 固定最短路木の一頂点から終点への短絡で総距離を最小化
documentation_of: ../../daily/algorithm/SharedCommuteShortcut.hpp
---

## 問題

正重み無向網で各人が同距離なら最小番号の次駅を選んで終点へ向かう。任意一点から一定時間で終点に短絡するとき全員の節約時間を最大化。

## API

`shared_commute_shortcut(demand,roads,home,time)` は `(最大総時短,同率最小の都市番号)`。`CommuteRoad{u,v,length}` の長さは正、人数・近道時間は `uint32_t`。需要がある都市が本来帰宅不能なら `invalid_argument`。積のオーバーフローは `overflow_error`。

## 計算量

時間 $O((N+M)\log (N+M))$、空間 $O(N+M)$。

## なぜ正しいか

最短距離を終点から計算し、各頂点から距離を正確に使い切る隣駅のうち最小番号を親とする。距離は親方向に必ず減少するので、降順に人を親へ加算すれば各設置候補を通る人数になる。節約はその人数と正の短縮幅の積。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SharedCommuteShortcut.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>p{0,2,3};std::vector<CommuteRoad>e{{0,1,4},{1,2,1}};
    assert(shared_commute_shortcut(p,e,0,1).first==15);
}
~~~
{% endraw %}
