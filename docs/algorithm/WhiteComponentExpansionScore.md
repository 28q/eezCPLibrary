---
title: 木の隣接頂点追加時の未選択連結成分サイズ和最大化
documentation_of: ../../daily/algorithm/WhiteComponentExpansionScore.hpp
---

## 問題

木で最初の駅を選び、その後は開通済み駅に隣接する未開通駅を順に開く。直前の未開通区域の大きさを毎回得点として、合計最大値と開始駅を求める。

## API

`white_component_expansion_score(parent)`。入力の根は木の表現用で、ゲームの開始駅とは独立。開始駅を決めれば、どの合法手順でも同じ得点になる。

## 計算量

時間・空間 $O(N)$。

## なぜ正しいか

開始駅を根とみなす。駅を初めて開く時点では、その子孫はどれも未開通で、親は既に開通している。得点はその部分木の大きさであり、合計は $N+\sum_v d(s,v)$。根を一辺動かすと、その子部分木の頂点までの距離は 1 減り、それ以外では 1 増える。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/WhiteComponentExpansionScore.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto [score,start]=white_component_expansion_score({-1,0,1,2});
    assert(score==10 && (start==0 || start==3));
}
~~~
{% endraw %}
