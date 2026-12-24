---
title: 2 山から異なる額を同時に消費する
documentation_of: ../../daily/algorithm/TwoPilePayment.hpp
---

2 山の残高 $P,Q$ と一手の消費額 $a,b$ がある。どちらの山から $a$ を取るかは手ごとに選べる。 両方を同時に使い切る手数または不可能を求める。

## API

名前空間は `eez::daily`。`two_pile_payments(piles,a,b)`。入力は長さ 2。片方の消費額は 0 でもよい。総消費 0 なら、空の 2 山のみ 0 手。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/TwoPilePayment.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(two_pile_payments(A{3,6},1,2)==3);
}
~~~

## 正当性と計算量

全手数 $t$ は総額を $a+b$ で割って決まる。$a\ge b$ として第 1 の山から $a$ を取る回数を $u$ とすれば、消費は $tb+u(a-b)$。整数 $0\le u\le t$ の存在が必要十分。$a=b$ のときは両方の消費額は自動的に等しい。

時間・追加空間とも $O(1)$。
