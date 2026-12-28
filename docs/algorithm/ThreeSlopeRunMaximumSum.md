---
title: 増加・減少・増加の三相を備えた連続区間和を最大化する
documentation_of: ../../daily/algorithm/ThreeSlopeRunMaximumSum.hpp
---

連続区間を山と谷で三つに分け、狭義増加、狭義減少、狭義増加の順で各相に一辺以上含める。区間和の最大値と折返点を求める。

## API

`eez::daily::three_slope_run_maximum_sum(a)`

sum、半開区間 left,end、山 peak、谷 trough。該当区間がなければ nullopt。

**計算量：** $O(N)$ 時間、$O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/ThreeSlopeRunMaximumSum.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(three_slope_run_maximum_sum({1,4,2,7})->sum==14);
}
~~~

## 成立する理由

現在位置で終わる最適和を相ごとに持つ。同じ向きの延長と、折返しで一段進む遷移だけを比較する。

**関連問題：** [LC3640](https://leetcode.com/problems/trionic-array-ii/)
