---
title: 各要素を必ず含むK要素部分集合の最大GCDを一括して求める
documentation_of: ../../daily/algorithm/AnchoredSubsetGcdCeilings.hpp
---

正整数列と $K$ が与えられる。添字ごとに、その添字を含む異なる $K$ 添字を選んだときの最大公約数を評価する。 各元添字について達成できる最大GCDを返す。

## API

`anchored_subset_gcd_ceilings(values,k,limit)`。$1\le K\le N$、値は正で既定100万以下。値域上限は明示的に変更可能（最大1000万）。重複値も添字が異なれば別個。

~~~cpp
#include "daily/algorithm/AnchoredSubsetGcdCeilings.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{6,10,15}; assert((anchored_subset_gcd_ceilings(a,2)==std::vector<std::uint32_t>{3,5,5}));
}
~~~

## 正当性と計算量

整数 $d$ の倍数が $K$ 個以上あるとき、このうち固定した $a_i$ がその倍数なら残り $K-1$ 個を選べる。成立する $d$ を昇順にその倍数の答えへ書き、最後に最大値を残す。もし選んだ集合のGCDの方が大きければそれも同条件を満たすので、得た最大値は実際のGCDとして達成される。

最大値 $U$ に対して時間 $O(N+U\log U)$、空間 $O(N+U)$。
