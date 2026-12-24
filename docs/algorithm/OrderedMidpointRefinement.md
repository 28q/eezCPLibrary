---
title: 隣り合う二整数のちょうど中点を挿入する
documentation_of: ../../daily/algorithm/OrderedMidpointRefinement.hpp
---

狭義増加列の隣接する二座標の整数中点だけを挿入して、目標の狭義増加列を作る。 挿入時に隣接する二点と新座標。

## API

`eez::daily::ordered_midpoint_refinement(p,q)`

両端や既存の点は消えず、奇数和の中点は挿入できない。同じ座標の重複は認めない。長さは q が長くてもよい。不能・不正は `std::nullopt`。

**計算量：** 初期長 $N$、目標長 $M$ として $O(N+M\log(M+1))$ 時間、$O(M)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/OrderedMidpointRefinement.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{-4,4},q{-4,-2,0,4};
    auto a=ordered_midpoint_refinement(p,q);
    assert(a && a->size()==2 && a->front().value==0);
}
~~~

## 成立する理由

元の点は最終列に順に残り、元の各隙間は独立に細分化される。一つ以上の新しい点がある隙間に最初に入る点は強制された中点。それが目標列にあるかを二分探索し、左右それぞれで繰り返す。全ての挿入が目的の点そのものなので、成功時の手数は差 $M-N$。
