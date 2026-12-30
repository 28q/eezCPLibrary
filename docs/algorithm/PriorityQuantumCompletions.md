---
title: 最大要素から固定量を減算し正でなくなるまでの削除順
documentation_of: ../../daily/algorithm/PriorityQuantumCompletions.hpp
---

正の作業量を持つ品を処理する。毎手、残量最大（同じなら元添字が小さい）の品を選び、残量を $K$ だけ減らす。0以下の品は完了する。 全品の完了順を、手を一回ずつ再現せずに返す。

## API

`priority_quantum_completions(work,k)` は0始まりの元添字を返す。作業量・量子は正64ビット。

~~~cpp
#include "daily/algorithm/PriorityQuantumCompletions.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint64_t>a{1,5,8,6}; assert((priority_quantum_completions(a,3)==std::vector<std::size_t>{3,1,2,0}));
}
~~~

## 正当性と計算量

残量が $K$ を超す品がある間は、残量が $K$ 以下の品は最大にならず、どの品もまだ完了しない。この段階が終わったとき各品の残量は $1+(w_i-1)\bmod K$。あとはその降順・同点添字順に一手ずつで完了する。

時間 $O(N\log N)$、空間 $O(N)$。
