---
title: 偶数と奇数の種類数が等しい最長の連続区間を求める
documentation_of: ../../daily/algorithm/DistinctParityBalanceWindow.hpp
---

整数列から、異なる偶数の個数と異なる奇数の個数が等しい最長の非空連続区間を求める。

## API

`eez::daily::distinct_parity_balance_window(a)`

半開区間。なければ nullopt。同じ値が何度現れても1種類に数える。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/DistinctParityBalanceWindow.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=distinct_parity_balance_window({2,5,4,3}); assert(p && p->second-p->first==4);
}
~~~

## 成立する理由

各左端について偶数の種類数と奇数の種類数の差を保持する。右端の値の直前出現より後の始点だけに±1を加算する。隣接左端では差が高々1変わるので、最小・最大から0に達する最初の位置を求められる。

**関連問題：** [LC3721](https://leetcode.com/problems/longest-balanced-subarray-ii/)
