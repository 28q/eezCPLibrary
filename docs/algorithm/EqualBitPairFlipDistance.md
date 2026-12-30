---
title: 隣接する 00↔11 の置換による二値列変換
documentation_of: ../../daily/algorithm/EqualBitPairFlipDistance.hpp
---

二値列 $P,Q$ に対し、隣接する $00$ と $11$ の置き換えだけで一致させる最小回数を求める。

## API

`eez::daily::equal_bit_pair_flip_distance(p,q)`

隣接する 01,10 は選べない。二値でない入力・長さ違い・到達不能は `std::nullopt`。数値は int64_t。 $N>\mathrm{INT\_MAX}$ は `std::length_error`。

**計算量：** $O(N)$ 時間、$O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/EqualBitPairFlipDistance.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{0,0,1}, q{1,0,0};
    assert(equal_bit_pair_flip_distance(p,q)==2);
}
~~~

## 成立する理由

奇数番目のビットだけを反転してから見ると、一手は異なる隣接ビットの交換になる。$1$ の個数が同じことが必要十分。各境界を越えなければならない $1$ の個数は、両列の左側の $1$ の個数差の絶対値。左から同順位の $1$ 同士を対応させれば、この下界を全境界で同時に達成する。
