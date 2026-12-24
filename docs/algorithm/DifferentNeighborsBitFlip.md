---
title: 左右の値が異なるときだけ中央を反転する
documentation_of: ../../daily/algorithm/DifferentNeighborsBitFlip.hpp
---

二値列の内部で、左隣と右隣が異なる場合だけ中央を反転し、指定列にする。 最小反転回数。両端は動かない。

## API

`eez::daily::different_neighbors_bit_flip_distance(p,q)`

長さ違い・非二値・到達不能は `std::nullopt`。単発の「左右も同時に押す」操作ではない。 N が INT_MAX を超えると `std::length_error`。

**計算量：** $O(N)$ 時間、$O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/DifferentNeighborsBitFlip.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{0,0,1},q{0,1,1};
    assert(different_neighbors_bit_flip_distance(p,q)==1);
}
~~~

## 成立する理由

隣接ビットが異なる境界を 1 として境界列を作る。合法な操作はその列の隣り合う 0,1 の交換とちょうど対応する。先頭ビットと境界数が一致することが必要十分。各境界の左側にある 1 の個数差の絶対値を足すと、1 が渡らなければならない距離の総和になる。左から同じ順位の 1 を対応させて順序を保つと達成できる。
