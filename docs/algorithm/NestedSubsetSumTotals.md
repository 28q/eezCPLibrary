---
title: 内側部分集合の和別に包含する部分集合対を数える
documentation_of: ../../daily/algorithm/NestedSubsetSumTotals.hpp
---

非負整数列の添字から $\varnothing\ne U\subseteq V$ を選ぶ。内側 $U$ の和が $0,\ldots,S$ となる各場合の組数を求める。

## API

`eez::daily::nested_subset_sum_totals(values,s,mod=998244353)`

内側が空の組を除き、指定法で和別の個数を返す。 要素と $S$ は非負、法は正 int。0 の要素による非空の和 0 も含む。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N(S+1))$ 時間、$O(S)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/NestedSubsetSumTotals.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=nested_subset_sum_totals({1,2},2); assert((q==std::vector<int>{0,2,2}));
}
~~~

## 成立する理由

各添字は内側に入れる、外側だけに入れる、どちらにも入れないの三択。後二者は和を変えず、内側に入れる場合だけ重みを加える。最後に内側が空の $2^N$ 通りを和 0 から引く。

**関連問題：** [ABC169F](https://atcoder.jp/contests/abc169/tasks/abc169_f)
