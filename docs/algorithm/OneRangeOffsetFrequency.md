---
title: 一区間に同じ値を加えて目標値の出現数を最大化する
documentation_of: ../../daily/algorithm/OneRangeOffsetFrequency.hpp
---

整数列 P の高々一つの連続区間に任意整数を加え、指定値 T の個数を最大にする。 最大個数、半開区間と加算量。

## API

`eez::daily::one_range_offset_frequency(p,target)`

空区間は無操作。入力は int、加算量は差が入る int64_t。

**計算量：** 相異値数 $U$ として $O(N\log(U+2))$ 時間、$O(U)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/OneRangeOffsetFrequency.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{2,1,2,2};
    auto a=one_range_offset_frequency(p,1);
    assert(a.frequency==3 && a.offset==-1);
}
~~~

## 成立する理由

利得が正ならある値 x を T に移す手であり、区間での利得は x の個数から元々 T の個数を引いた値。各 x の出現時だけ Kadane の状態を更新し、前回の出現との間にいくつ T が入ったかを累積カウンタ一つで差し引く。
