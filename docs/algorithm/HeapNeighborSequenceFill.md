---
title: 隣が二分ヒープの親子になるように整数列の穴を埋める
documentation_of: ../../daily/algorithm/HeapNeighborSequenceFill.hpp
---

上限付き正整数列の一部が指定される。隣接値の一方が他方の二進ヒープ番号の親（2で割った商）になるように未指定値を埋める。

## API

`eez::daily::heap_neighbor_sequence_fill(a,cap)`

0を未指定として受け取り、可能なら完成列、不能なら nullopt。 上限は正の int。指定値は $1\ldots\mathrm{cap}$。上限が一の場合も判定する。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N+A\log C)$ 時間、結果込み $O(N+\log C)$ 空間。$A$ は指定位置数、$C$ は値上限。

## 使用例

~~~cpp
#include "daily/algorithm/HeapNeighborSequenceFill.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=heap_neighbor_sequence_fill({4,0,1,0,3},10); assert(!p);
}
~~~

## 成立する理由

隣接条件で許される辺は上限までの二分木。固定した二点の間の歩数が木距離以上かつ同じ偶奇であれば、最短路に二歩の往復を足せる。左右端が指定されない部分は任意の隣へ行って戻るだけで埋まる。

**関連問題：** [CF1981C](https://codeforces.com/contest/1981/problem/C)
