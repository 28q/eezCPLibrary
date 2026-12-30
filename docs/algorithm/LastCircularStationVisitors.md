---
title: 円環上の等速移動で各点の最終訪問者となる位置の個数
documentation_of: ../../daily/algorithm/LastCircularStationVisitors.hpp
---

## 問題

円環駅列に巡回者の初期駅と向きが与えられる。全員が毎分一駅進み、時刻 $M$ までに最後に各駅を訪れた巡回者すべてを数に含め、各人に該当する駅数を求める。

## API

`count(n, guests, steps)` は入力順に各人の駅数を返す。`Guest{start,clockwise}` の駅は 0 始まり。時刻 0 の訪問も含める。同時に最後なら全員に加算し、誰も訪れない駅は除く。

## 計算量

駅数 $N$、人数 $G$ に対し時間・空間 $O(N+G)$。

## なぜ正しいか

時計回りの人の終了駅が $e$ なら、駅 $x$ の最終訪問からの経過時間は $x$ から $e$ までの時計回り距離である。逆向きも同様。各駅からそれぞれの向きに最も近い終了駅を二周走査で求め、その距離が時刻上限以下のうち最小なら加点する。同じ向き・終了駅の人は全経路が一致するため、最後に全員へ同じ点を配る。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/LastCircularStationVisitors.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using P=LastCircularStationVisitors;std::vector<P::Guest> g{{0,true},{0,false}};
    auto a=P::count(4,g,2);assert(a[0]==3 && a[1]==3);
}
~~~
{% endraw %}
