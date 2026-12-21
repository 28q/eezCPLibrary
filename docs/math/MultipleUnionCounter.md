---
title: いずれかの約数で割り切れる整数の個数と和
documentation_of: ../../daily/math/MultipleUnionCounter.hpp
---

## 問題

正の約数候補と上限 \(X\) が与えられる。候補の少なくとも一つの倍数である正整数の個数と和を求める。

## API

`MultipleUnionCounter<T>(divisors,max_query[,state_budget]), count_leq(x), sum_leq(x)`

区間は $[1,x]$。$x=0$ なら個数・和とも0。照会上限を超える $x$ は `std::out_of_range`。
約数候補は `vector<uint64_t>`。候補0、または `state_budget=0` は `std::invalid_argument`。空の候補列は有効で、結果は常に0。
同値・冗長な約数を落としてから構築する。最小公倍数を作る際に上限を検査する。
係数と中間積は \(T\) に従う。固定幅整数では全中間値を収めるか剰余型を使う。\(S\) は最大の非零状態数で、各候補を処理した後の非零係数の件数が予算を超えると `std::length_error`。
`states()` は最終的に残った係数の件数。予算は一時的なメモリ使用量のバイト上限ではない。\(D\) は入力候補数。

## 計算量

$S\ge2$ では構築 $O(D^2+DS\log S)$、領域 $O(D+S)$、照会 $O(S)$。$S\le1$ では構築 $O(D^2)$、照会は定数時間。空の候補列は定数時間・領域。

## 使用例

~~~cpp
#include "daily/math/MultipleUnionCounter.hpp"
#include <cassert>
#include <cmath>
#include <vector>
int main() {
    const eez::daily::MultipleUnionCounter<long long> index({2,3},100);
    assert(index.count_leq(6)==4 && index.sum_leq(6)==15);
}
~~~
