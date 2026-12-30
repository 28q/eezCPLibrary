---
title: 各辺高々二回の木歩道で初回頂点報酬−辺費用の最大値
documentation_of: ../../daily/algorithm/TwiceTraversableTreeRewards.hpp
---

## 問題

駅には初回報酬、道路には片道料金がある。各辺高々二回の制限で、指定二駅間で稼げる最大利益を求める。

## API

`TwiceTraversableTreeRewards(parent,fare,reward)` は親への運賃と頂点報酬をとる。全て非負。`profit(s,t)` は同駅発着も可。

## 計算量

構築時間・空間 $O(N\log N)$、照会 $O(\log N)$。

## なぜ正しいか

幹の外の枝は往復するか使わないかである。枝の向こうの、そこから出て戻る報酬を $B$、運賃を $w$ とするとその枝の寄与は $\max(0,B-2w)$。終点を隣へ進めると $B-w$ に変わり、差は $\min(B,2w)-w$。各向きの $B$ を木 DP で求め、差の和を LCA で合成する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TwiceTraversableTreeRewards.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    TwiceTraversableTreeRewards q({-1,0,0},{0,2,1},{3,4,7});
    assert(q.profit(1,2)==11 && q.profit(0,0)==8);
}
~~~
{% endraw %}
