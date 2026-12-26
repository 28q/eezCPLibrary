---
title: 同行・同列へ跳べる足場から最少何個を外せば二地点を分離できるか
documentation_of: ../../daily/algorithm/RookStoneCut.hpp
---

S,T と普通の足場、空白からなる盤を与える。同行または同列にある足場へ距離を問わず跳べる。S,T 以外から取り除く足場の最少個数と具体的な取り除き方を求める。

## API

`rook_stone_cut(g)`。S,T は各1個、o=普通の足場、.=空。最初から非連結なら空リストに成功する。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RookStoneCut.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto c=rook_stone_cut({"So",".T"});
    assert(c && (*c==std::vector<Cell>{{0,1}}));
}
~~~
{% endraw %}

## 正当性

行と列を頂点とし、足場のある交点が行頂点と列頂点をつなぐ辺だと捉える。普通の足場を外すことが容量1の無向辺を切ることに等しい。S の2頂点を始点に、T の2頂点を終点に連結して最小カットを取り、その両側にまたがる足場を返す。

## 計算量・制約

$V=H+W$、普通の足場数 $P$ として時間 $O(HW+V^2(P+1))$、領域 $O(HW+V+P)$（Dinic の一般上界）。
