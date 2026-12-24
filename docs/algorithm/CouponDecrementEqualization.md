---
title: 1・2・5 の引き算で全値をそろえる
documentation_of: ../../daily/algorithm/CouponDecrementEqualization.hpp
---

一手で 1 要素から 1、2、5 のいずれかを引く。整数は負になってもよい。 全値を等しくする最小手数を求める。

## API

名前空間は `eez::daily`。`equalize_with_125_decrements(values)`。空なら 0。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/CouponDecrementEqualization.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(equalize_with_125_decrements(A{1,5,5})==3);
}
~~~

## 正当性と計算量

差 $d$ は 5 を最大限、残りに 2 を最大限使えば最少枚数で表現できる（5 未満の剰余を確認し、$d+5$ の最適コストは $d$ より 1 多い）。目標値を元の最小値より 5 以上下に置いた解は、目標を 5 上げれば各要素 1 手ずつ改善。従って 5 通りのみ調べる。

要素数 $N$ に対して時間 $O(N)$、追加空間 $O(1)$。
