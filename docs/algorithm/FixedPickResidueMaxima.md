---
title: ちょうど K 項を選んだ和の最大値を剰余別に求める
documentation_of: ../../daily/algorithm/FixedPickResidueMaxima.hpp
---

符号付き整数列から添字の異なる $K$ 項を選ぶ。選択和を $D$ で割った各剰余について、達成可能な最大の和を求める。

## API

`eez::daily::fixed_pick_residue_maxima(values,k,d)`

剰余順の optional<int64_t> を返す。不可能な剰余と負の最適値を区別する。 $0\le K\le N,D>0$。$K=0$ では剰余 0 の和 0 だけ達成できる。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $K>0$ で $O(NKD)$ 時間、$O(KD)$ 空間。$K=0$ は $O(D)$。

## 使用例

~~~cpp
#include "daily/algorithm/FixedPickResidueMaxima.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto a=fixed_pick_residue_maxima({-1,4,2,3},2,3); assert(a[0]==6 && a[1]==7 && a[2]==5);
}
~~~

## 成立する理由

個数と剰余が同じなら、大きな部分和だけを残しても後の同一選択で大小は逆転しない。個数を降順に更新し同じ項の二重使用を防ぐ。

**関連問題：** [ABC281D](https://atcoder.jp/contests/abc281/tasks/abc281_d)
