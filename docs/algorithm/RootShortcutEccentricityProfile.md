---
title: 追加辺長ごとに根の離心度を最小化する木への一辺追加
documentation_of: ../../daily/algorithm/RootShortcutEccentricityProfile.hpp
---

## 問題

各辺の長さが1の木に新しい辺を一本追加する。追加辺長ごとに、根から全駅への最大最短距離を最小にした値を求める。

## API

`profile(parent)`。根だけ親が −1。返す配列の `x-1` 番目が辺長 $x$ に対する答え。

## 計算量

時間・空間 $O(N\log N)$。

## なぜ正しいか

短縮に使えるのは根に近い端から遠い端への向きだけで、近い端を根に変えても悪化しない。偏心度を $h$ 以下にするには、元の深さが $h$ を超える頂点を追加先から半径 $h-x$ で覆えばよい。必要半径はそれらの点の木上の直径の半分の切上げ。深さ降順に直径端点を更新し、可能な $h$ の最小値を二分探索する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/RootShortcutEccentricityProfile.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert((RootShortcutEccentricityProfile::profile({-1,0,1,2})==std::vector<int>{2,2,3,3}));
}
~~~
{% endraw %}
