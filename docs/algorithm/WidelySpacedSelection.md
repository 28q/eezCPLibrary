---
title: 候補座標から互いに離れたものを選ぶ
documentation_of: ../../daily/algorithm/WidelySpacedSelection.hpp
---

整数直線上の候補座標から添字の異なる $K$ 点を選ぶ。 任意の二点間の最小距離が最大となる選択と、その距離を求める。

## API

`widely_spaced_selection(coords,k)` は `(distance,indices)`。$2\le K\le N$。座標は符号付き32ビット、重複可、距離は符号なし32ビット。

~~~cpp
#include "daily/algorithm/WidelySpacedSelection.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t> a{1,2,3,4,7}; auto [d,p]=widely_spaced_selection(a,3); assert(d==3 && p.size()==3);
}
~~~

## 正当性と計算量

距離 $d$ を固定する。各点を可能な限り左に置くと、どの合法配置の対応する点より右へ行かない（帰納法）。よって左詰めの貪欲で $K$ 点置けるかが分かる。$d$ に関する単調性で最大値を二分探索する。

座標幅 $W$ として時間 $O(N\log N+N\log(W+2))$、空間 $O(N)$。
