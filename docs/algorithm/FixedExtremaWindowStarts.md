---
title: 最小値と最大値が指定値に一致する区間の左端をまとめる
documentation_of: ../../daily/algorithm/FixedExtremaWindowStarts.hpp
---

整数列と下限 $L$、上限 $H$ に対して、各右端で区間最小値が $L$、区間最大値が $H$ に等しい全左端を求める。

## API

`eez::daily::fixed_extrema_window_starts(a,lo,hi)`

右端を含む各位置 i に対して、合法な左端の整数範囲 [first,second) を返す。各幅を足せば全件数。 $L\le H$。両者が等しくてもよい。合法な区間がなければ幅 0。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間、出力以外に $O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/FixedExtremaWindowStarts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=fixed_extrema_window_starts({1,3,5,2,7,5},1,5); assert(q[3].first==0 && q[3].second==1);
}
~~~

## 成立する理由

範囲外の値が最後に出た位置より後でなければならず、最後の $L$ と最後の $H$ の両方より後にはできない。この必要十分な二つの不等式が左端の連続した範囲を与える。

**関連問題：** [LC2444](https://leetcode.com/problems/count-subarrays-with-fixed-bounds/)
