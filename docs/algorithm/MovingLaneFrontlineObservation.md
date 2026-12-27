---
title: 横切る複数車線の移動区間で観測線の最前列に出る車両
documentation_of: ../../daily/algorithm/MovingLaneFrontlineObservation.hpp
---

## 問題

異なる車線の各車両は同じ長さ一の区間で、各自一定の速さで右に進む。固定観測線を通過している間に、正の時間だけ最も手前に見える車両の集合を求める。

## API

`visible(runners)`。`Runner{back,depth,unit_time}` の車両は $[-back,1-back]$ から右へ進む。`back` と一単位の所要時間は正の `uint32_t`、奥行き `depth` は相異なる。接する一瞬だけの目撃は数えない。

## 計算量

時間 $O(N\log N)$、空間 $O(N)$。

## なぜ正しいか

車両が観測線を横切るのは時刻 $(back-1)r$ から $back\,r$。開始・終了時刻の間では観測線に重なる車両集合は一定で、奥行きが最小の一台だけが見える。同じ時刻の開始終了を全て処理してから次時刻までの最小を記録することで一瞬だけの接触を除く。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/MovingLaneFrontlineObservation.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using P=MovingLaneFrontlineObservation;std::vector<P::Runner> a{{2,1,3},{3,2,3},{5,100,1}};
    auto v=P::visible(a);assert(v.size()==2 && v[1]==1);
}
~~~
{% endraw %}
