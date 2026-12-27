---
title: 許可辺上の交換を同時に1回だけ行う
documentation_of: ../../daily/algorithm/GraphOneRoundSwaps.hpp
---

## 問題

頂点の値列に対し、端点の重ならない辺集合上で同時交換し、目標列に一致させる。

## API

`graph_one_round_swaps(p,q,edges)` は使う辺番号列、不能なら `nullopt`を返す。

ラウンドは空でもよい。値の重複・多重辺可。

## 計算量

N は頂点数、M は辺数。 時間 $O(N+M\sqrt N)$、領域 $O(N+M)$。

## なぜ正しいか

不一致頂点は目標と現在値の向きが逆の頂点と交換するしかない。値の大小で二分でき、この二部グラフの完全マッチングが必要十分。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/GraphOneRoundSwaps.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto a=graph_one_round_swaps(std::vector<int>{1,2},std::vector<int>{2,1},std::vector<std::pair<int,int>>{ {0,1} }); assert(a && a->size()==1);
}
~~~
{% endraw %}
