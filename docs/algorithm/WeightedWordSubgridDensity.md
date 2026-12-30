---
title: 部分矩形内の指定文字列出現長合計と半周長の比の最大化
documentation_of: ../../daily/algorithm/WeightedWordSubgridDensity.hpp
---

英大文字盤と重複のない辞書に対し、部分矩形内で東西南北に現れる語の長さの総和を、矩形の縦横長の和で割る。最大値とそれを達成する部分矩形数を求める。

## API

`weighted_word_subgrid_density(grid,words)`。空辞書ならすべての非空矩形が得点0で最適。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/WeightedWordSubgridDensity.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=weighted_word_subgrid_density({"AA"},{"A"}); assert(v.numerator==8 && v.denominator==3 && v.count==1);
}
~~~
{% endraw %}

## 正当性

単語と逆順語をトライに登録し、各行・列の区間に完全に含まれる全出現の長さを前計算する。矩形の水平得点は行方向の累積和、垂直得点は右端を延ばすごとに追加する1列の値で求まる。全矩形を一度ずつ評価し、比は交差積で正確に比較する。

## 計算量・制約

辞書総長を $D$ とし、時間 $O(D+H^2W^2)$、空間 $O(D+HW(H+W))$。両辺100以下、$D\le5000$。
