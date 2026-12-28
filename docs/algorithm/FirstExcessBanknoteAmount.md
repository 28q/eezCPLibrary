---
title: 割り切り鎖の額面で、最少枚数が指定上限を初めて超える金額を求める
documentation_of: ../../daily/algorithm/FirstExcessBanknoteAmount.hpp
---

最小額面1で、各額面は次の額面の約数である。各額面の紙幣を無限に使える。 支払に必要な最少枚数が上限を超える最小の正金額と、最適な額面別枚数を返す。

## API

`first_excess_banknote_amount(coins,cap)`。額面・枚数上限は非負64ビット。答えが64ビット外なら例外。

~~~cpp
#include "daily/algorithm/FirstExcessBanknoteAmount.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint64_t>a{1,10,100};assert(first_excess_banknote_amount(a,13).amount==59);
}
~~~

## 正当性と計算量

小額面から見て次の額面に両替できる枚数以上は最少表現に現れない。この混合基数の桁に合計 $cap+1$ 枚を小さい桁から上限まで詰めると、同じ枚数の全表現で最小の金額となる。さらに多い枚数の表現は一枚除けばより少額になる。

額面数 $N$ に対し時間・出力空間 $O(N)$。
