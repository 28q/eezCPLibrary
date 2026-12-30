---
title: 時刻巻き戻し操作を許す全頂点訪問閉歩道の最小時刻上限
documentation_of: ../../daily/algorithm/RewindClockStationCoverTour.hpp
---

## 問題

木の根から時刻 0 で出発する。移動は時計を一つ進め、同じ駅でだけ時計を非負の過去に戻せる。同じ駅と時刻の組を再訪せず、全駅訪問後に根へ戻るときの最小最大時刻と行程を求める。

## API

`RewindClockStationCoverTour::solve(parent)` は `Result{maximum, visits}`。親 -1 の根から開始し、駅・時刻は 0 始まり。`visits` の先頭は `(root,0)`、末尾は根。操作数の最小化ではない。

## 計算量

時間・空間 $O(N)$、訪問記録は $3N-2$ 個。

## なぜ正しいか

どの辺も往復が必要なので各駅には異なる正時刻で次数回以上到着し、最大次数 $D$ が下界。子への一往復を、親の時計をちょうど一つ進める操作として組み立てる。時刻 $t$ で着いた非根では、まず $D$ までに可能なだけ子を訪ね、残りの子を訪ねた結果が $t-1$ になる時刻まで一度だけ戻す。子が高々 $D-1$ 個なので戻し先は非負、前半・後半の時刻も重ならない。そこから親へ進むと所望の時刻になる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/RewindClockStationCoverTour.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto r=RewindClockStationCoverTour::solve(std::vector<int>{-1,0,0});
    assert(r.maximum==2 && r.visits.size()==7 && r.visits.back().first==0);
}
~~~
{% endraw %}
