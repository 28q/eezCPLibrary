---
title: 指定済みセルを保ち四近傍が異なる辞書順最小の彩色を完成する
documentation_of: ../../daily/algorithm/LexicographicGardenColoring.hpp
---

盤に未定セルと固定の色がある。昇順の5色以上のパレットで隣接セルが異なるようにして、行優先の辞書順最小の完成盤を返す。

## API

`lexicographic_garden_coloring(board,palette)`。ドットは未定。パレットは重複なしの昇順英大文字5..26色。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/LexicographicGardenColoring.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Bits a;a.emplace_back(".A.");auto z=lexicographic_garden_coloring(a,"ABCDE");assert(z&&z->front()=="BAB");
}
~~~
{% endraw %}

## 正当性

未定マスの最大次数は4なので5色以上なら、隣にある全固定色（後方も含む）を除いて選んだ任意の色が最後まで延長可能。各位置で最小の色にすると全体が辞書順最小。

## 計算量・制約

色数 $K$ として時間 $O(HWK)$、出力以外の補助空間 $O(K)$。
