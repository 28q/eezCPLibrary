---
title: 各桁の硬貨で過払いと釣銭も使い枚数を減らす
documentation_of: ../../daily/algorithm/RadixPaymentChange.hpp
---

基数 $b$ の累乗硬貨が無制限にあり、硬貨の支払い・釣銭受け取りのどちらも 1 枚 1 手である。 指定額を正味支払う最少枚数を求める。

## API

名前空間は `eez::daily`。`minimum_radix_coin_actions(little_endian_digits,base)`。下位桁から順に渡す。$b<2$ や $b$ 以上の桁は `invalid_argument`。先頭の高位 0 は自由。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/RadixPaymentChange.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(minimum_radix_coin_actions(A{9,9},10)==2);
}
~~~

## 正当性と計算量

下位桁の実効値は元桁に繰り上げ 0 または 1 を足した $v$。その桁を $v$ 枚そのまま払うか、$b-v$ 枚受け取って上位を 1 増やすかだけで足りる。同じ符号の下位硬貨 $b$ 枚は上位 1 枚と交換でき、相殺する 2 枚も最適には現れない。最上位を抜けた繰り上げは 1 枚で払う。

桁数 $D$ に対して時間 $O(D)$、追加空間 $O(1)$。
