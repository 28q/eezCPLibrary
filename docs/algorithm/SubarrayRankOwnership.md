---
title: 各要素が区間内で第 k 最大になる区間数を求める
documentation_of: ../../daily/algorithm/SubarrayRankOwnership.hpp
---

整数列と順位 $k$ が与えられる。各位置を含む区間のうち、その位置が第 $k$ 最大になる区間の数を位置別に求める。

## API

`eez::daily::subarray_rank_ownership(values,k)`

長さ $N$ の 64 bit 個数列。値で重み付けすれば第 $k$ 最大値の全区間合計も得られる。 $k\ge1$。同値では元添字が小さい方が上位。$k>N$ なら全要素 0。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $k\le N$ で $O(N(\log N+k))$ 時間、$O(N+k)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/SubarrayRankOwnership.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=subarray_rank_ownership({1,3,2},2); assert((q==std::vector<std::int64_t>{1,0,2}));
}
~~~

## 成立する理由

大きい順に位置を加え、上位の位置を左右それぞれ近い順に記録する。左に $p$ 個、右に $k-1-p$ 個の上位要素が入る端点数を掛け、左右への配分を足す。

**関連問題：** [ABC140E](https://atcoder.jp/contests/abc140/tasks/abc140_e)
