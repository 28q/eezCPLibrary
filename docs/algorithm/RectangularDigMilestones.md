---
title: 矩形内の全セルが挿入済みになる最早時刻
documentation_of: ../../daily/algorithm/RectangularDigMilestones.hpp
---

整数格子のセルを順に選択済みにする。各指定長方形について、内部の全セルが選択済みになる最初の操作回数を求める。 各矩形の最初の完了時刻または未完了を返す。

## API

`rectangular_dig_milestones(h,w,events,regions)`（名前空間 `eez::daily::board`）

正の盤。`DigRect{top,bottom,left,right}` の行列区間は半開。重複発掘・重複領域・交差を許す。空領域の答えは0、一度も揃わない領域は `nullopt`。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RectangularDigMilestones.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto r=rectangular_dig_milestones(1,2,{{0,1},{0,1},{0,0}},{{0,1,0,2}}); assert(r[0]==3);
}
~~~
{% endraw %}

## 判定の根拠

セルの最初の発掘時刻を記録し、未発掘を無限大にする。領域内の最後の発掘時刻はその最大値なので、静的二次元区間木で時間順のシミュレーションを繰り返さずに問い合わせできる。

## 計算量と契約

イベント数 $E$、領域数 $Q$ として時間 $O(HW+E+Q\log(H+1)\log(W+1))$、返値を除く領域 $O(HW)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
