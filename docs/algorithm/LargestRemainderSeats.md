---
title: 比例配分を床と余りの降順で整数化する方法
documentation_of: ../../daily/algorithm/LargestRemainderSeats.hpp
---

非負の人数 $w_i$ と配る枠数 $H$ が与えられる。各群の理想枠数は $Hw_i/\sum w_i$。まず床を配り、残りは小数部分が大きい群から 1 枠ずつ配る。 同じ余りは小さい添字を優先した配分を厳密な整数計算で返す。

## API

`largest_remainder_seats(weights,h)` は各群への非負32ビット枠数。総人数は64ビット以内。総人数 0 でも枠数 0 は全 0、正の枠数は不正。

~~~cpp
#include "daily/algorithm/LargestRemainderSeats.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> w{5,3,2}; auto s=largest_remainder_seats(w,7); assert((s==std::vector<std::uint32_t>{4,2,1}));
}
~~~

## 正当性と計算量

全ての理想枠は分母が同じなので、整数積 $Hw_i$ の商が保証枠、剰余の大小が小数部分の大小に一致する。余る枠数は各小数部分の和であり、正の余りを持つ群の個数以下。浮動小数を使わずに最後まで規定通り配分できる。

時間 $O(N\log N)$、空間 $O(N)$。
