---
title: 八近傍でより小さい数とより大きい数が同数でない順位盤を構成する
documentation_of: ../../daily/algorithm/UnequalNeighborRankCanvas.hpp
---

縦横2以上の盤面を1からHWまでの相異なる順位で埋める。各セルの周囲八方向の盤内セルについて、そのセルより順位が小さい個数と大きい個数が異なる配置を返す。

## API

`unequal_neighbor_rank_canvas(h,w)`。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/UnequalNeighborRankCanvas.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto z=unequal_neighbor_rank_canvas(3,4); assert(z[1][0]>z[2][3]);
}
~~~
{% endraw %}

## 正当性

0始まり偶数行を先に、奇数行を後に埋め、行内は左から昇順にする。境界の近傍数は奇数。内側のセルは同列近傍の六つが全て大きいか全て小さく、左右から小・大を一つずつ得る。

## 計算量・制約

時間・出力空間 $O(HW)$。
