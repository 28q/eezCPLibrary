---
title: 間隔を空けて同時加算する最少ラウンド
documentation_of: ../../daily/algorithm/SeparatedParallelIncrements.hpp
---

一ラウンドに選ぶ位置同士の距離を K 以上に保ち、選んだ全位置に 1 加算して目標列にする。 最少ラウンド数と位置別の巡回区間。

## API

`eez::daily::separated_parallel_increments(p,q,gap)`

gap は正。長さ違い・減少を要する場合は `std::nullopt`。一致時 rounds=0。位置 i の加算ラウンドは begin から length 個、rounds で巡回する。 $N>\mathrm{INT\_MAX}$ は `std::length_error`。

**計算量：** $O(N)$ 時間、構成出力に $O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/SeparatedParallelIncrements.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p(4), q{1,3,2,1};
    auto a=separated_parallel_increments(p,q,2);
    assert(a && a->rounds==5);
}
~~~

## 成立する理由

幅 $K$ の窓の中の任意の二点は同じラウンドに選べないため、窓内の不足量合計の最大値 $M$ が下界。$K>N$ なら全列を窓とする。全不足を位置順に連結して $0,1,\ldots,M-1$ のラウンドを順に巡回割当する。どの窓でも連続して高々 $M$ 個を使うので同じラウンドは重ならず、下界に達する。
