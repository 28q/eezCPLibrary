---
title: 空の行・列を拡幅した後の全点対マンハッタン距離和を求める
documentation_of: ../../daily/algorithm/EmptyBandGalaxyDistances.hpp
---

点を置いた0/1盤で、点のない行・列にだけ正整数F倍の幅を与える。拡幅後のすべての異なる点対のマンハッタン距離の総和を、画像を拡張せずに求める。

## API

`empty_band_galaxy_distances(bits,factor)`。F=1は元の盤。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/EmptyBandGalaxyDistances.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(empty_band_galaxy_distances({"100","000","001"},3)==8);
}
~~~
{% endraw %}

## 正当性

横・縦を別々に、隣接する2行または2列の境界で距離を足す。左側にL点、右側にR点があれば間の距離はLR対に一度ずつ寄与する。空き帯だけ距離をFに変えれば全寄与を正確に集計できる。

## 計算量・制約

時間 $O(HW)$、補助空間 $O(H+W)$。
