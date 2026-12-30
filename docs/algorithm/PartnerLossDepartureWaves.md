---
title: 削除済み隣接頂点数が初期次数の半分以上となる同時削除時刻
documentation_of: ../../daily/algorithm/PartnerLossDepartureWaves.hpp
---

## 問題

初期離脱する地点と無向の提携関係が与えられる。元の相手の半数以上が去ると次の回に離脱する。各地点の最初の離脱回を求める。

## API

`rounds(n,pairs,seeds)`。同じ地点は重複して初期指定してもよい。自己辺、重複辺は不可。孤立地点は初期指定がなければ残留する。

## 計算量

重複辺検査を含め時間 $O((N+M)\log(N+M))$、空間 $O(N+M)$。

## なぜ正しいか

初期離脱は第 0 回。提携先が離脱するたびに数え、初期相手数の半数切上げへ達した直後の回に離脱させる。時刻順にキューを処理するため、最初に閾値を満たす回が得られる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/PartnerLossDepartureWaves.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert((PartnerLossDepartureWaves::rounds(4,{{0,1},{1,2},{1,3}},{2,3})==std::vector<int>{2,1,0,0}));
}
~~~
{% endraw %}
