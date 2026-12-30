---
title: 帰着期限内の歩道で初訪問頂点だけの利得和最大化
documentation_of: ../../daily/algorithm/HomecomingFirstVisitPrizes.hpp
---

## 問題

正の所要時間を持つ道路網で、期限内に出発地点へ戻る。初めて立ち寄った駅でだけ得られる賞品の合計最大値と旅程を求める。

## API

`homecoming_first_visit_prizes(prize, roads, depot, budget)`。道路 `(a,b,time)` は無向、所要時間は正。自己ループ・並行路可。出発駅の賞品も得る。

## 計算量

最短所要時間 $w$、最大次数 $D$、期限 $T$ とし $H=\lfloor T/w\rfloor$。時間 $O((N+M)\log(N+M)+(H+1)\max(2,D)^H)$、空間 $O(N+M+H)$。短い期限向け。

## なぜ正しいか

現在地から帰れる最短所要時間をあらかじめ求め、それすら間に合わない分岐だけ捨てる。残りの歩行を列挙し、訪問回数が 0 から 1 になる駅のみ加算する。帰着した全状態を候補にするので、最適旅程を取りこぼさない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/HomecomingFirstVisitPrizes.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto a=homecoming_first_visit_prizes({4,6},{{0,1,3}},0,6);
    assert(a.score==10 && a.walk.front()==0 && a.walk.back()==0);
}
~~~
{% endraw %}
