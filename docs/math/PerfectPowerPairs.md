---
title: 積が完全冪になる符号付き整数の組数
documentation_of: ../../daily/math/PerfectPowerPairs.hpp
---

## 問題

符号付き整数列と正の整数 $$K$$ が与えられる。積が整数の $$K$$ 乗になる添字対 $$i<j$$ を数える。

## API

`perfect_power_pairs(values,k)`

`span<const int64_t>` と `unsigned k` を渡す。答えは `uint64_t` で、範囲外なら `std::overflow_error`。
$K=0$ は `std::invalid_argument`。$K=1$ は全ての添字対が対象。空または1要素の列は0対。
$$0^K=0$$。偶数乗では非負の積のみ、奇数乗では負の積も数える。実際の積は計算しない。
必要な素因数分解は、絶対値ごとに一度だけ行う。$K>126$ では0・$1$・$-1$ 以外の積が $K$ 乗になることはなく、素因数分解しない。計算量は固定 64 ビット幅で、分解時間は入力の値に依存する。

## 計算量

素因数分解を除き、$N\ge2$ で時間 $$O(N\log N)$$、領域 $$O(N)$$。$N\le1$ は定数。

## 使用例

~~~cpp
#include "daily/math/PerfectPowerPairs.hpp"
#include <cassert>
#include <vector>
int main() {
    const std::vector<std::int64_t> a{-2,-8,2,8,0};
    assert(eez::daily::perfect_power_pairs(a,2)==6);
}
~~~
