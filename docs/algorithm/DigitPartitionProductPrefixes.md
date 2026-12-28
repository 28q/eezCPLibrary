---
title: 数字列を区切った全成分積の和を接頭辞別に求める
documentation_of: ../../daily/algorithm/DigitPartitionProductPrefixes.hpp
---

基数 $B$ の数字列の各非空接頭辞を、すべての位置で自由に区切る。各区切り方で得た整数の積を全通り足す。

## API

`eez::daily::digit_partition_product_prefixes(digits,radix=10,mod=998244353)`

出力 [i] は長さ i+1 の接頭辞の答えを指定法で割った余り。 基数2以上、法1以上。先頭零および値0の成分を許す。

**計算量：** $O(N)$ 時間、出力を除き $O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/DigitPartitionProductPrefixes.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto z=digit_partition_product_prefixes({1,2,3}); assert(z[2]==188);
}
~~~

## 成立する理由

最後の成分の各候補値に新桁をつなぐと、これまでの値の基数倍に新桁を足す。後者の係数はそれより前の全接頭辞の分割積和の累計であり、空接頭辞は1とする。

**関連問題：** [ABC288F](https://atcoder.jp/contests/abc288/tasks/abc288_f)
