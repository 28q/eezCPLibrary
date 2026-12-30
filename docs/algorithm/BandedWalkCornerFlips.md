---
title: 隣接差±1・各点上下限付きの局所極値反転による列変換
documentation_of: ../../daily/algorithm/BandedWalkCornerFlips.hpp
---

各歩幅が ±1 の高度列を、各点の許容高度帯から出ずに内側の山と谷を入れ替えて変形する。 最小反転数。端点は固定。

## API

`eez::daily::banded_walk_corner_flip_distance(p,q,low,high)`

左右の隣が同じ高さの点を反射し、その高さだけ ±2。端点違い、不正な歩道・帯・長さ違いは `std::nullopt`。上下限は両端を含む。 N が INT_MAX を超えると `std::length_error`。

**計算量：** $O(N)$ 時間、$O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/BandedWalkCornerFlips.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{0,1,0}, q{0,-1,0}, lo(3,-1), hi(3,1);
    assert(banded_walk_corner_flip_distance(p,q,lo,hi)==1);
}
~~~

## 成立する理由

一手で一か所だけ 2 動くため、絶対高度差の総和の半分が下界。二道の各点の低いほうを取った道も歩幅 ±1 で、帯内にある。現在の道がこの低い道より高い点のうち、現在高度が最大の点は山：より高い隣があればその隣でも低い道との差が正となり、最大性に反する。山を下げて低い道に合わせ、もう片方からの操作を逆にたどる。差が 2 ずつ縮み、帯も破らない。
