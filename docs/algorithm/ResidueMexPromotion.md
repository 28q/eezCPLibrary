---
title: 固定歩幅の増減で MEX を最大にする
documentation_of: ../../daily/algorithm/ResidueMexPromotion.hpp
---

非負整数の多重集合に対し、1 個を $h$ 増減できる。値が負になる操作は禁止。 達成可能な MEX の最大値を求める。

## API

名前空間は `eez::daily`。`maximum_residue_preserving_mex(values,h)`。$h=0$ は `invalid_argument`。入力の順序は無関係。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/ResidueMexPromotion.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(maximum_residue_preserving_mex(A{5,2,1,7},3)==0);
}
~~~

## 正当性と計算量

各剰余の個数は不変で、逆に同じ剰余の非負の値へは単調な増減だけで到達できる。0 から順に必要な剰余の 1 個を予約し、足りなくなる最初の整数が最大 MEX。$N$ を超える MEX には少なくとも $N+1$ 個必要なので探索範囲も有限。

要素数 $N$ に対して時間 $O(N)$、追加空間 $O(\min(N,h))$。
