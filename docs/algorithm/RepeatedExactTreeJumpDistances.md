---
title: 木距離 K の遷移のみで各頂点へ到達する最少遷移数
documentation_of: ../../daily/algorithm/RepeatedExactTreeJumpDistances.hpp
---

## 問題

木で現在地から距離がちょうど指定値の頂点へ跳べる。始点から各駅に着くまでの最少ジャンプ数を求める。

## API

`minimum(parent,source,k)`。単位辺の木で $K\ge1$。始点は 0 回。

## 計算量

$K<N$ の場合は時間・空間 $O(NK)$。$K\ge N$ は $O(N)$。

## なぜ正しいか

距離 $K$ の一跳躍は木上の $K$ 歩の即時折返しのない行程と等しい。駅・跳躍内の歩数ごとに、最初に到着した方向から許される全辺を一度展開する。別方向から着く機会があれば、最初の到着で禁止された一辺だけを追加展開すれば十分。跳躍境界では折返しも許し、幅優先で最少手数を得る。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/RepeatedExactTreeJumpDistances.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert((RepeatedExactTreeJumpDistances::minimum({-1,0,1,2,3},0,2)==std::vector<int>{0,-1,1,-1,2}));
}
~~~
{% endraw %}
