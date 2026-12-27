---
title: 回復量と容量のあるエネルギーを固定順の仕事に配分し評価を最大化する
documentation_of: ../../daily/algorithm/RenewableActivityEnergy.hpp
---

容量 $E$ で満充電から始める。仕事 $i$ にエネルギーを任意の整数単位使うと単位あたり $v_i$ を得て、終了後に容量を超えない範囲で $R$ 回復する。 最大評価と各仕事で使う整数エネルギーを返す。

## API

`renewable_activity_energy(capacity,recovery,values)`。容量・回復・単価は非負32ビット、仕事100万件以下。最大評価が64ビット超なら例外。

~~~cpp
#include "daily/algorithm/RenewableActivityEnergy.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{1,3,1}; auto z=renewable_activity_energy(5,2,a); assert(z.value==19 && z.spent[1]==5);
}
~~~

## 正当性と計算量

次に今より高い単価が現れる仕事 $j$ を単調スタックで求める。今から $j$ までに回復する分以外を残せば $j$ で満充電できる。それ以上残した一単位は、次の高単価までに捨てるか同額以下で使うため今使ってよい。逆にその量を割って低い単価で使う必要はない。先に高単価がなければ全量使う。

時間 $O(N)$、空間 $O(N)$。
