---
title: 区間の要素数が区間和の剰余に等しい区間を数える
documentation_of: ../../daily/algorithm/LengthEqualsSumRemainder.hpp
---

整数列から非空区間を取り、要素和を正の $K$ で割った標準剰余がその長さに等しくなる区間の個数を求める。

## API

`eez::daily::length_equals_sum_remainder(values,k)`

右端位置ごとの個数と全体の合計を返す。 $K>0$。負の要素も許す。剰余は $0\ldots K-1$ なので長さ $K$ の区間は含まない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/LengthEqualsSumRemainder.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=length_equals_sum_remainder({1,1,1},3); assert(q.total==5);
}
~~~

## 成立する理由

各値から 1 を引いた列の区間和が $K$ の倍数で、かつ長さが $K$ 未満であることと同値。左端候補の対応する累積剰余頻度を長さ制限付きで維持する。

**関連問題：** [ABC146E](https://atcoder.jp/contests/abc146/tasks/abc146_e)
