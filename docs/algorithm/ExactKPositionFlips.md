---
title: 異なるちょうど K 添字の同時ビット反転による列変換
documentation_of: ../../daily/algorithm/ExactKPositionFlips.hpp
---

各操作で異なるちょうど K 個の添字を選び、そのビットを反転して目標二値列に一致させる。 最小操作回数。固定長の連続区間ではない。

## API

`eez::daily::exact_k_position_flip_distance(p,q,k)`

選ぶ位置は隣接しなくてよい。範囲外の K・非二値・長さ違い・到達不能は `std::nullopt`。K=0 は一致する場合だけ可能。 $N>\mathrm{INT\_MAX}$ は `std::length_error`。

**計算量：** $O(N)$ 時間、$O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/ExactKPositionFlips.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p(5), q{1,0,0,0,0};
    assert(exact_k_position_flip_distance(p,q,3)==3);
    assert(!exact_k_position_flip_distance(p,q,2));
}
~~~

## 成立する理由

不一致数を $D$、手数を $m$ とする。各位置の反転数は $0$ 以上 $m$ 以下、不一致なら奇数、一致なら偶数。よって総数 $mK$ は $D$ と同じ偶奇で、最小 $D$、最大 $mN-H$ の間にある必要がある。ここで $H=D$（$m$ 偶数）、$H=N-D$（$m$ 奇数）。これで十分：各位置の反転数を 2 ずつ増やせばこの範囲の同じ偶奇の総数を全て作れる。各位置の反転を円形に並べた $m$ 個の手番へ順に割り振ると、各手番はちょうど $K$ 個、同じ位置は同じ手番に重ならない。二つの偶奇について下界から最小候補を直接計算する。
