---
title: 左が 1 の位置だけ点反転する
documentation_of: ../../daily/algorithm/EastFacilitatedFlips.hpp
---

二値列 $P,Q$ に対し、左隣が $1$ のときだけその位置を反転して一致させる最短手順を求める。

## API

`eez::daily::east_facilitated_flips(p,q)`

返り値は実際にこの順で押せる位置列。長さ違い・非二値・到達不能は `std::nullopt`。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/EastFacilitatedFlips.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{1,0,0}, q{1,0,1};
    assert((east_facilitated_flips(p,q)==std::vector<std::size_t>{1,2,1}));
}
~~~

## 成立する理由

右から、直右を反転するために一度でも自分が 1 にならねばならないかを追う。元も目標も 0 なら、一時的な 0→1→0 が必要な場合だけ二手を計上する。元と目標の異なる位置には少なくとも一手が必要。すべての 0→1 を左から、次に 1→0 を右から実行すれば各下界が同時に達成できる。先頭を変える必要が生じたときだけ不可能。
