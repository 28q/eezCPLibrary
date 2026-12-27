---
title: 第 k 区間の和が k の倍数になる分割
documentation_of: ../../daily/algorithm/OrdinalDivisiblePartitions.hpp
---

整数列を空でない連続区間に分ける。左から第 $k$ 区間の総和が $k$ で割り切れる分割数を、区間数別に求める。

## API

`eez::daily::ordinal_divisible_partitions(values,mod)`

長さ $N+1$ の配列の添字 $k$ に、ちょうど $k$ 区間に分ける方法数を法 $M$ で返す。 値は符号付き64ビット。法は正の int、素数でなくてよい。空列では空分割を一通りとする。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N^2)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/OrdinalDivisiblePartitions.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto a=ordinal_divisible_partitions({1,2,3,4},1000); assert((a==std::vector<int>{0,1,1,0,1}));
}
~~~

## 成立する理由

区間の和が $k$ の倍数になる条件は、両端で累積和の剰余が一致すること。区間数ごとに前段の通り数を剰余別に足し、現在の位置には直前までの端点だけを使う。累積和そのものを作らないので全長の和が64ビットを超えてもよい。

**関連問題：** [ABC207E](https://atcoder.jp/contests/abc207/tasks/abc207_e)
