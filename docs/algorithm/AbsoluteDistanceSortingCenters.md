---
title: 一つの中心からの絶対距離を非減少順にする
documentation_of: ../../daily/algorithm/AbsoluteDistanceSortingCenters.hpp
---

全要素を一度だけ同じ整数 x からの絶対距離に置換し、できた列を非減少にする。 指定閉区間内の可能な x の全範囲。

## API

`eez::daily::absolute_distance_sorting_centers(p,lo,hi)`

P は int。x の指定範囲は符号付き 64 ビット。該当中心が無ければ std::nullopt。

**計算量：** $O(N)$ 時間、$O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/AbsoluteDistanceSortingCenters.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{3,1,5};
    auto a=absolute_distance_sorting_centers(p,-20,20);
    assert(a && a->first==2 && a->second==3);
}
~~~

## 成立する理由

隣り合う a,b の距離の大小は二点の中点だけで切り替わる。a<b なら $2x\le a+b$、a>b ならその逆。等しい二点は条件を与えない。負の奇数も切上げ・切捨てを区別して各条件を区間に交差させる。
