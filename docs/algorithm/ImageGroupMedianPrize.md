---
title: 全品を非空の指定群数に分け、各群の中央値の和を最大化する
documentation_of: ../../daily/algorithm/ImageGroupMedianPrize.hpp
---

整数評価の列を $M$ 個の空でないグループに分ける。偶数個の中央値は中央二項の算術平均とする。 最大の中央値和の2倍を、半整数の丸めなしで返す。

## API

`image_group_median_prize(a,m)`。32ビット符号付き評価100万個まで。空列を0群に分けるときのみ0、その他の不可能な群数は `nullopt`。

~~~cpp
#include "daily/algorithm/ImageGroupMedianPrize.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(image_group_median_prize({11,24,10},2)==69);
}
~~~

## 正当性と計算量

二群の最大要素を単独群にして残りを合併しても中央値和は減らない。任意のしきい値について、群内の半数超・ちょうど半数・半数未満がしきい値以上なら中央値の寄与を1・半分・0と見なす。元の二群の寄与和が1以下なら最大要素が補う。1.5なら最大を外した残りの半数以上、2なら過半数がまだしきい値以上である。全しきい値で積み上げると主張を得る。この操作で上位 $M-1$ 個を単独群にできる。

時間 $O(N\log N)$、空間 $O(N)$。
