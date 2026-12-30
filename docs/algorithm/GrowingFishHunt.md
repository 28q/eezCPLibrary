---
title: 現在値より小さい最寄りセルの削除と段階的な閾値増加
documentation_of: ../../daily/algorithm/GrowingFishHunt.hpp
---

魚の大きさが記された盤面で、初期サイズ2の捕食者は自分より大きな魚を通れず、小さな魚だけを食べる。最短距離、上の行、左の列の順に次の獲物を選び、現在サイズと同数食べるたびに成長する。停止までの移動時間と捕食順を求める。

## API

`growing_fish_hunt(a,start)`。0は空きで、開始セルも0。魚は正の整数。毎回、隣接セル間の移動を1秒とする。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/GrowingFishHunt.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto r=growing_fish_hunt({{0,1},{1,0}},{0,0});
    assert(r.time==3&&r.size==3&&(r.meals.front()==Cell{0,1}));
}
~~~
{% endraw %}

## 正当性

現在の大きさ以下のセルだけでBFSして、最短で食べられる魚までの層をすべて調べる。同距離の行・列順も比較して1匹だけを消す。次の状態は規則から一意なので、これを繰り返せばよい。

## 計算量・制約

セル数 $N=HW$、食べた魚数 $F$ として時間 $O(N+FN)$、領域 $O(N)$。
