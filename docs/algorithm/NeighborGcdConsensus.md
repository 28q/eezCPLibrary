---
title: 隣接二数の片方を GCD にして一様化する
documentation_of: ../../daily/algorithm/NeighborGcdConsensus.hpp
---

隣接する二数の最大公約数で片方を上書きし、正整数列を指定された定数列にする。 最短の上書き先・相手列。

## API

`eez::daily::neighbor_gcd_consensus(p,target)`

全要素と target は正であること。不能・不正値は `std::nullopt`。空列は 0 手。

**計算量：** 最大値のビット長を $B$ とすると $O(NB)$ 回の GCD 計算（各 $O(B)$ 回の剰余演算）。作業用と手順で $O(N+B)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/NeighborGcdConsensus.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{2,6,3,4};
    auto a=neighbor_gcd_consensus(p,1);
    assert(a && a->size()==4);
}
~~~

## 成立する理由

全体の GCD は不変であり、目標値に一致する必要がある。目標値の要素が初めからあれば、そこから広げて全ての非一致位置をちょうど一回ずつ直せる。なければ GCD が目標になる最短区間の長さを $L$ とする。目標値の初出には、連続する影響範囲を結ぶ少なくとも $L-1$ 本の境界で操作が必要。その後は残り $N-1$ 点も一度ずつ変える必要がある。最短区間を左から畳み込み、得た一点から左右に伝播すれば達成。各右端の異なる GCD と、それを作れる一番右の左端だけを持つ。

**関連問題：** [LeetCode 2654](https://leetcode.com/problems/minimum-number-of-operations-to-make-all-array-elements-equal-to-1/)（目標値 1）
