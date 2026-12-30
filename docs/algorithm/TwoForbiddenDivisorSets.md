---
title: 指定倍数を除いた互いに重ならない二集合の最大要素の最小化
documentation_of: ../../daily/algorithm/TwoForbiddenDivisorSets.hpp
---

正整数を 2 袋に必要個数ずつ入れる。第 1 袋では $a$ の倍数、第 2 袋では $b$ の倍数を禁じ、同じ数は全体で 1 回まで。 使用する整数の最大値の最小を求める。

## API

名前空間は `eez::daily`。`minimum_avoiding_set_maximum(need_a,need_b,a,b)`。0 除数は `invalid_argument`。不可能は `nullopt`。両袋空なら 0。 引数はすべて `uint32_t`。

~~~cpp
#include "daily/algorithm/TwoForbiddenDivisorSets.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(minimum_avoiding_set_maximum(2,2,2,3)==4);
}
~~~

## 正当性と計算量

最大値を $T$ と固定する。一方の袋に使える整数は $T-\lfloor T/a\rfloor$ 個、もう一方も同様。どちらかに使えるものは $T-\lfloor T/\operatorname{lcm}(a,b)\rfloor$ 個。2 袋だけなので両者個別の需要と合計需要を満たせば十分（片側専用を優先して残りは共有可能）。単調性で二分探索する。

必要個数の和 $S$ に対し二分探索 $O(\log S)$、ほか最大公約数に $O(\log\min(a,b))$、追加空間 $O(1)$。 対数の引数は計算量表記では最低 2 とする。
