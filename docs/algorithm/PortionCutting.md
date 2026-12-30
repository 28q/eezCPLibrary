---
title: 分割可能な非負量から同サイズ K 個を取り出す最大サイズ
documentation_of: ../../daily/algorithm/PortionCutting.hpp
---

山を自由に整数サイズに切れるが、別の山どうしを合体できない。余りを捨てて、同じ正のサイズの取り分を $K$ 個以上作る。 取り分サイズの最大値を求める。

## API

名前空間は `eez::daily`。`maximum_equal_portion(piles,k)`。$K>0$ が必要（0 は `invalid_argument`）。不可能なら 0。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/PortionCutting.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(maximum_equal_portion(A{5,8,6},3)==5);
}
~~~

## 正当性と計算量

サイズ $s$ の取り分を山 $x$ から $\lfloor x/s\rfloor$ 個まで得られ、各山は独立。個数の総和が $K$ 以上かを調べれば必要十分。条件は $s$ に関して単調なので二分探索する。

山数 $N$、最大値 $M$ に対して時間 $O(N\log M)$、追加空間 $O(1)$。 対数の引数は計算量表記では最低 2 とする。
