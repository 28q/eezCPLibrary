---
title: 一例外を除き正負一の列で取り得る区間和を圧縮する
documentation_of: ../../daily/algorithm/UnitStepSubarraySumBands.hpp
---

高々一点だけ例外を含み、それ以外は $-1$ または $1$ の整数列から、両端を削って連続区間を残す。その和として得られる全整数を列挙せず整理する。

## API

`eez::daily::unit_step_subarray_sum_bands(a)`

空区間の和零を含む、互いに素な高々二つの閉整数区間。 例外は任意の int。二点以上が正負一でなければ無効。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間、$O(1)$ 作業空間。

## 使用例

~~~cpp
#include "daily/algorithm/UnitStepSubarraySumBands.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=unit_step_subarray_sum_bands({1,10,-1}); assert(p.size()==2 && p[0]==std::make_pair(std::int64_t(-1),std::int64_t(1)));
}
~~~

## 成立する理由

正負一の側だけで得られる和は、接頭和が一刻みで動くため最小値と最大値の間をすべて埋める。例外を含む場合は左の接尾和帯・例外値・右の接頭和帯の和で別の一帯になる。最後に二帯を合わせる。

**関連問題：** [CF2043C](https://codeforces.com/contest/2043/problem/C)
