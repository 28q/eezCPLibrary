---
title: 距離上限列との全点マッチングを可能にする整数座標の集合
documentation_of: ../../daily/algorithm/AnchorDistanceAllocation.hpp
---

数直線上の品の座標と、各品に一つずつ配る距離上限の袋がある。拠点を整数 $x$ とし、品と距離枠の対応は自由に決める。 全ての品が割当枠に収まる拠点の個数と、連続する拠点の閉区間を返す。

## API

`anchor_distance_allocation(points,limits)` は `count,intervals` を返す。非空かつ同じ長さで、座標の絶対値と非負の距離上限はいずれも $10^{18}$ 以下。

~~~cpp
#include "daily/algorithm/AnchorDistanceAllocation.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::int64_t> p{0,4},l{1,3}; auto r=anchor_distance_allocation(p,l); assert(r.count==2 && r.intervals.front().first==1);
}
~~~

## 正当性と計算量

上限を昇順に並べる。$j$ 番目の上限内にある品が少なくとも $j+1$ 個あれば、小さい上限から貪欲に未使用品を一つずつ割り当てられる。これは必要条件でもある。品 $p$ が上限 $l_j$ を満たす拠点は閉区間 $[p-l_j,p+l_j]$。これらの端点を掃引し、各枠での品数と違反枠の総数を更新する。

時間 $O(N^2\log N)$、空間 $O(N^2)$。
