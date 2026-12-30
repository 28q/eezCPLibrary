---
title: 値 x−1 が隣接している要素 x の削除による列変換
documentation_of: ../../daily/algorithm/LowerNeighborErasure.hpp
---

現在隣接している値のどちらかが x−1 のときに限り x の位置を削除できる。目標列を残せるか判定する。 各削除位置と実行時に隣接している donor の元添字。

## API

`eez::daily::lower_neighbor_erasure(p,q,limit)`

何もない列外には donor がいない。左右どちらでも可。既定 N≤350、絶対上限 2000。予算超過は `std::length_error`、到達不能は `std::nullopt`。

**計算量：** $O(N^3+MN^2)$ 時間、$O(N^2+MN)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/LowerNeighborErasure.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{0,1,2},q{0};
    auto a=lower_neighbor_erasure(p,q);
    assert(a && a->front().index==2 && a->front().donor==1);
}
~~~

## 成立する理由

残す二点に挟まれた開区間は他の隙間と独立。隙間から最後に消す点 k には左端か右端が一つ小さい必要があり、k を残したまま左右の開区間を先に消せれば十分。この区間 DP と Q の各要素をどの添字として残すかの部分列 DP を組み合わせる。配列端には donor にならない番兵を置き、元添字の手順を後順で出す。
