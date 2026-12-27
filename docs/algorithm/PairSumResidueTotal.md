---
title: 異なる二位置の和をそれぞれ剰余に直してから全対ぶん足す
documentation_of: ../../daily/algorithm/PairSumResidueTotal.hpp
---

非負整数列と正整数 $M$ を与える。相異なる二位置の順序なし対を全て一度ずつ選ぶ。 各対の和の $M$ による剰余を合計した正確な整数を返す。

## API

`pair_sum_residue_total(values,m)`。列長30万以下、$1\le M\le10^8$。生の値は符号なし64ビット可。最後だけ法を取る問題ではない。

~~~cpp
#include "daily/algorithm/PairSumResidueTotal.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint64_t> a{4,6,7}; assert(pair_sum_residue_total(a,10)==4);
}
~~~

## 正当性と計算量

入力を剰余に直すと一対の和で引くべき $M$ は高々一つ。剰余を昇順にし、各左端について和が $M$ 以上になる最小の右位置を単調なポインタで数える。法を取る前の総和は各要素が $N-1$ 回現れるため直接得られる。

時間 $O(N\log N)$、空間 $O(N)$。
