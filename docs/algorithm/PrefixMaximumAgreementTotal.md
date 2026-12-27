---
title: 区間ごとの接頭最大を保って別列との一致数を最大化する
documentation_of: ../../daily/algorithm/PrefixMaximumAgreementTotal.hpp
---

同長の列 $A,B$ がある。任意の区間について、その区間内の全ての接頭最大を $A$ と同じに保つ列のうち、$B$ との位置一致数を最大にする。全区間の最大一致数の和を求める。

## API

`eez::daily::prefix_maximum_agreement_total(a,b)`

合計と、各位置が一致に寄与できる区間数。合計が int64_t に入らないと overflow_error。 値は符号付き int。区間内では元の列にない値も選べる。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/PrefixMaximumAgreementTotal.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=prefix_maximum_agreement_total({3,1},{3,2}); assert(q.total==3);
}
~~~

## 成立する理由

$A_i=B_i$ なら位置 $i$ を含む全区間で一致可能。それ以外では、直前までに $\max(A_i,B_i)$ 以上が現れたときだけ $B_i$ を置ける。支配された過去位置を除いた単調スタックから、その値以上の最も近い左位置を二分して数える。

**関連問題：** [CF2137F](https://codeforces.com/contest/2137/problem/F)
