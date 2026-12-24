---
title: 剰余の和が指定値となるペアで全消去する
documentation_of: ../../daily/algorithm/ResiduePairClearing.hpp
---

多重集合から 2 個を選び、和を $m$ で割った余りが $t$ のときだけ消去できる。 すべて消せるか判定する。

## API

名前空間は `eez::daily`。`residue_pair_clearable(values,m,t)`。$m=0$ や $t\ge m$ は `false`。負でない 32 bit の値を扱う。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/ResiduePairClearing.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(residue_pair_clearable(A{1,3,5,7},4,0));
}
~~~

## 正当性と計算量

剰余 $r$ の相手は一意な補剰余 $s=(t-r)\bmod m$ である。相異なる対では両頻度が一致、自己補剰余では頻度が偶数、これが各剰余類で必要十分。個体の商は関係しない。

要素数 $N$、出現剰余数 $D$ に対し時間 $O(N\log D)$、追加空間 $O(D)$。 対数の引数は計算量表記では最低 2 とする。
