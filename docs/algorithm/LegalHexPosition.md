---
title: 勝利で終局する六角格子の石配置が合法かを判定
documentation_of: ../../daily/algorithm/LegalHexPosition.hpp
---

ひし形の六角格子に X と O が交互に1石ずつ置く。Xが先手で上下、Oが左右をつないだ瞬間に終局する。与えた盤面が対局の途中または終局直後として到達可能かを求める。

## API

`legal_hex_position(g)`。正方形の文字列配列、空きは `.`。斜めの隣接は右上と左下。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/LegalHexPosition.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(legal_hex_position({"XO","X."})==HexPosition::x_wins);
}
~~~
{% endraw %}

## 正当性

勝者がいるなら石数がその手番と合い、勝者の最後の1石を消すと勝利経路がすべて消えなければならない。逆に消して双方が未勝利なら、そこへ至る任意の交互配置は単調性により途中でも未勝利である。勝者なしなら石数だけで十分。

## 計算量・制約

$N$ を辺長として時間 $O(N^4)$、領域 $O(N^2)$。
