---
title: 等差数列の表記を順に連結した値の剰余を求める
documentation_of: ../../daily/algorithm/ConcatenatedProgressionResidue.hpp
---

同じ基数で表記した非負の等差数列を順につなぐ。連結結果を指定法で割った余りを、文字列を展開せずに求める。

## API

`eez::daily::concatenated_progression_residue(count,first,step,mod,radix=10)`

項数0なら空の値0。0自体は1桁。 非負の公差、各項は uint64 に収まること。法は正の uint32、基数2以上。

**計算量：** 同じ桁数のまとまりが $D$ 個なら $O(D\log(N+2)+\log_B(V+2))$ 時間、$O(1)$ 空間（最大項 $V$）。

## 使用例

~~~cpp
#include "daily/algorithm/ConcatenatedProgressionResidue.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(concatenated_progression_residue(3,9,1,1000000)==91011);
}
~~~

## 成立する理由

桁数が同じ区間では、連結済み値を基数の桁数乗でずらし、現在項を足し、次の項に公差を足す。この三成分の一次変換をまとめて累乗する。桁境界は整数で判定する。

**関連問題：** [ABC129F](https://atcoder.jp/contests/abc129/tasks/abc129_f)
