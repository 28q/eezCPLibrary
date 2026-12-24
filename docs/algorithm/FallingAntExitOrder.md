---
title: 衝突で向きを変えるアリの落下順を復元する
documentation_of: ../../daily/algorithm/FallingAntExitOrder.hpp
---

## 問題

棒の内側の相異なる位置にアリがいて、速さ1で進む。出会うと両者とも反転し、端で落ちる。各個体の落下時刻・端・番号を求める。

## API

`falling_ant_exit_order(length,pos,right)` は実際の個体番号つきの落下イベントを返す。

pos と length は uint32_t。right は0が左、1が右。同時に両端で落ちる場合は左、右の順で返す。入力位置の整列は不要。

## 計算量

N は入力要素数。 時間 $O(N\log N)$、領域 $O(N)$。

## なぜ正しいか

ラベルを無視すれば、等速の2体が跳ね返ることと交差することは同じ。直進した場合の時刻を並べる。ラベルつきのアリは追い越せないので、左端から落ちるたびに残る最左のラベル、右端なら最右のラベルを取り出す。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/FallingAntExitOrder.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> x{2,7}; std::vector<int> right{1,0};
    auto s=falling_ant_exit_order(10,x,right);assert(s[0].ant==0 && s[0].time==7 && !s[0].right);
}
~~~
{% endraw %}
