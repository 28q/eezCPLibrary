---
title: 敷き詰め済み二段ドミノを隣接異色に塗る
documentation_of: ../../daily/algorithm/TwoRowDominoColorings.hpp
---

二段盤のドミノの敷き方と色数 K に対し、辺を共有する別々のドミノが異色になる塗り方の数を求める。

## API

`two_row_domino_colorings(blocks,k,mod)`。左からVは縦ドミノ1枚、Hは上下二枚の横ドミノ（幅2）。空列は1通り。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/TwoRowDominoColorings.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(two_row_domino_colorings("VH",3,100)==6);
}
~~~
{% endraw %}

## 正当性

境界に現れる色は縦1色または横2色。V→V は K−1、V→H は (K−1)(K−2)、H→V は K−2 通り。H→H は上段色が前の下段と同じとき K−1 通り、他の K−2 通りの各選択には下段 K−2 通りである。

## 計算量・制約

ブロック数 $B$ に対し時間 $O(B)$、追加空間 $O(1)$。
