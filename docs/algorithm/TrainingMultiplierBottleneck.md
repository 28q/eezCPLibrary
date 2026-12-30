---
title: 単位減算予算と倍率の割当で最大の積を最小化
documentation_of: ../../daily/algorithm/TrainingMultiplierBottleneck.hpp
---

値 $a_i$ と倍率 $f_j$ の 2 袋を一対一に割り当てる。先に $K$ 手まで値を単位減算でき、負にはできない。 割り当て後の最大積を最小化する。

## API

名前空間は `eez::daily`。`minimum_trained_product_cap(values,multipliers,budget)`。個数不一致は `invalid_argument`。空入力は 0。倍率 0 も可能。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/TrainingMultiplierBottleneck.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(minimum_trained_product_cap(A{3,5},A{2,4},2)==8);
}
~~~

## 正当性と計算量

上限 $T$ の下、倍率 $f>0$ が許す値は $\lfloor T/f\rfloor$ 以下。元値が大きいほど大きな許容量を与えると切り捨て量の総和は増えない（交差を交換）。従って元値昇順・倍率降順の対応が予算消費を最小にする。この対応で必要減算数が $K$ 以下かを二分探索する。

個数 $N$、初期最大積 $V$ として時間 $O(N\log N+N\log V)$、追加空間 $O(N)$。 対数の引数は計算量表記では最低 2 とする。
