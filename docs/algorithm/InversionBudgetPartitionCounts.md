---
title: 各区間の転倒数に上限を設けた分割を数える
documentation_of: ../../daily/algorithm/InversionBudgetPartitionCounts.hpp
---

整数列を非空の連続区間に分割し、各区間内の転倒数を $K$ 以下にする。各接頭辞について分割の個数を求める。

## API

`eez::daily::inversion_budget_partition_counts(a,k)`

結果の添字 i は先頭 i 項の分割数で、法は $10^9+7$。空の接頭辞は 1 通り。 転倒は左の要素が右より厳密に大きいペア。$K\ge0$。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/InversionBudgetPartitionCounts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=inversion_budget_partition_counts({3,1,2},0); assert(q==std::vector<int>({1,1,1,2}));
}
~~~

## 成立する理由

右端を進めながら Fenwick 木で新しい転倒数を足し、上限を超えたら左端の要素を除く。合法な最終区間の左端は連続するので、過去の分割数の累積和の差が漸化式になる。

**関連問題：** [典型90 089](https://atcoder.jp/contests/typical90/tasks/typical90_ck)
