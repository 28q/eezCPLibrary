---
title: 辺一端の付け替え列で指定葉間距離を実現する木の構成
documentation_of: ../../daily/algorithm/DailyLeafDistanceReattachments.hpp
---

## 問題

頂点数と日ごとの距離が与えられる。各日に一本以下の辺の片端を付け替え、指定距離の葉対を持つ初期木と操作列を構成する。

## API

`DailyLeafDistanceReattachments::build(n,distance)` が `Plan{edges,days}` を返す。$N\ge3$、各距離は $2\ldots N-1$。頂点は 0 始まり。各 `Day{leaf,before,after}` は `leaf` の辺を変更する。変更不要の日は 3 要素とも `-1`。

## 計算量

日数を $Q$ として時間・空間ともに $O(N+Q)$。

## なぜ正しいか

初期木は $0,1,\ldots,N-1$ の道とし、最後の頂点だけを可動葉にする。距離 $d$ の日にはその親を $d-1$ に付け替えれば、0 は葉のまま、可動葉からの距離は $d$ となる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/DailyLeafDistanceReattachments.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> ds{4,2,2};
    auto p=DailyLeafDistanceReattachments::build(5,ds);
    assert(p.days[0].leaf==-1 && p.days[1].after==1 && p.days[2].leaf==-1);
}
~~~
{% endraw %}
