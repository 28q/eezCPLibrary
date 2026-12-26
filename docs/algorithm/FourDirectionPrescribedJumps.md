---
title: 長さ指定の跳躍を四方向に割り振り目標座標へ着く
documentation_of: ../../daily/algorithm/FourDirectionPrescribedJumps.hpp
---

## 問題

指定長のジャンプごとに東西南北の一方向を選び、指定最終座標に至る方向列を構成する。

## API

`prescribed_compass_jumps(lengths,x,y,sum_limit)` は原点から $(x,y)$ までの `R/L/U/D` 列。`uint32_t` の跳躍長は 0 も許す。`sum_limit` は実際に保持する部分和の上限（既定 4,000,000）、超過なら `length_error`。目標は `int32_t`。

## 計算量

跳躍数 $N$、必要な最大部分和 $S$ として時間 $O(N(1+S/64)+S)$、空間 $O(N+S)$。

## なぜ正しいか

斜め座標 $u=x+y, v=x-y$ では四方向の一歩が二つの独立な符号選択に一致する。総長 $T$ に対し、正に振る長さの総和をそれぞれ $(T+u)/2,(T+v)/2$ にすればよい。大きい目標は補集合を使い、一度の部分和 DP から二つの証人を復元する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/FourDirectionPrescribedJumps.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{2,3};auto moves=prescribed_compass_jumps(a,2,3);
    assert(moves && *moves=="RU");
}
~~~
{% endraw %}
