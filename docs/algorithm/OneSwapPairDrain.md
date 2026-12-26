---
title: 隣接交換を一度だけ許して隣接ペア消去で全点を空にする
documentation_of: ../../daily/algorithm/OneSwapPairDrain.hpp
---

非負整数列で初めに高々一度だけ隣接交換し、その後は隣り合う二点から同時に一ずつ減らす。すべてを零にできるか求める。

## API

`eez::daily::one_swap_pair_drain(a)`

成功なら交換する左添字（−1 は不要）と各辺の減算回数、不能なら nullopt。 隣接関係は固定され、零になっても点は消えない。負値の入力は無効。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/OneSwapPairDrain.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=one_swap_pair_drain({1,1,2}); assert(p && p->swap_left==1);
}
~~~

## 成立する理由

左から処理すると各辺の必要回数は一意。交換候補の外側は左右から求めた残量が変わらない。交換した中央の辺について両辺から要求される回数が一致し非負であれば十分。

**関連問題：** [CF1474D](https://codeforces.com/contest/1474/problem/D)
