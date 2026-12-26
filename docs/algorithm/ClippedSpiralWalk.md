---
title: 盤外も通る右回り螺旋の訪問順を盤内だけ列挙する
documentation_of: ../../daily/algorithm/ClippedSpiralWalk.hpp
---

長方形の開始セルから右、下、左、上の順に 1,1,2,2,3,3,… 歩ずつ進み続ける。盤外に出ても曲がり方は変えない。盤内の全セルを初めて訪れる順序を求める。

## API

`clipped_spiral_walk(h,w,start)`。縦横正、開始セルは盤内。大きく盤外を通る線分は歩数分のループを行わない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ClippedSpiralWalk.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto a=clipped_spiral_walk(1,4,{0,2});
    assert((a==std::vector<Cell>{{0,2},{0,3},{0,1},{0,0}}));
}
~~~
{% endraw %}

## 正当性

各直線区間の開始・終了を歩数から直接計算し、その区間のうち長方形に含まれる添字の共通部分のみ列挙する。起点の周囲の各リングを螺旋が重複なく一周するので盤内から漏れない。

## 計算量・制約

時間 $O(HW)$、出力以外の領域 $O(1)$。直線区間数は $O(\max(H,W))$。
