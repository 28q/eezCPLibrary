---
title: 交差しない順方向辺の逐次追加による始点終点最短距離
documentation_of: ../../daily/algorithm/NoncrossingRoadShortcutStream.hpp
---

## 問題

一方向の一本道に、互いに厳密交差しない順方向の近道を順次加える。追加のたびに端から端への最少辺数を求める。

## API

`noncrossing_road_shortcut_stream(n, additions)`。区間 $(a,b)$ は $0\le a<b<N$。$a<c<b<d$ の厳密交差は禁止し、入力時に検査する。包含・共有端は可。

## 計算量

非交差検査は $O(Q\log Q)$。その後の全更新合計 $O(N+Q)$、空間 $O(N+Q)$。

## なぜ正しいか

採用中の最短経路を単方向リストにする。新辺がその経路の途中を飛ばすなら、間の頂点を全て除ける。厳密交差は禁止なので、飛ばされた頂点を後で発進点にしても既存の飛び越しの外へ抜けられない。一度除いた頂点は再訪不要である。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/NoncrossingRoadShortcutStream.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert((noncrossing_road_shortcut_stream(5,{{1,3},{0,4}})==std::vector<int>{3,1}));
}
~~~
{% endraw %}
