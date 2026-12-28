---
title: 同色・異色で重量の閾値が異なる交換後の色列を数える
documentation_of: ../../daily/algorithm/TwoThresholdColorSwapCount.hpp
---

各玉の色と重さ、および同色と異色の重量和上限が与えられる。該当する二玉の位置を何回でも交換できる。 到達できる異なる色列数を法 $10^9+7$ で返す。

## API

`two_threshold_color_swap_count(balls,same,different)`。玉は (色,非負重量)。$N\le10^6$。

~~~cpp
#include "daily/algorithm/TwoThresholdColorSwapCount.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<int,std::uint32_t>> a{ {0,2},{1,1},{0,2} };assert(two_threshold_color_swap_count(a,0,3)==3);
}
~~~

## 正当性と計算量

交換可能な玉を辺で結ぶと成分内の任意置換ができる。同色辺はその色の最軽量の玉へ張るだけで十分。異色辺の両端は、それぞれの色と異なる最軽量玉へつながり、この二つの代表もつながる。各成分の多項係数を掛ける。

時間 $O(N\log N)$、空間 $O(N)$。
