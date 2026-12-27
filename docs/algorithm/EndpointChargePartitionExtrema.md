---
title: 各区間の両端を足す分割費用の最小・最大を全個数で求める
documentation_of: ../../daily/algorithm/EndpointChargePartitionExtrema.hpp
---

整数列を空でない連続区間に分け、各区間の最初と最後の値を足して費用とする。区間数 $1,\ldots,N$ ごとの最小・最大費用を求める。

## API

`eez::daily::endpoint_charge_partition_extrema(values)`

区間数 $k$ の結果は k-1 番。長さ 1 の区間はその値の 2 倍を計上する。 値は符号付き int。空列は空の分布。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/EndpointChargePartitionExtrema.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=endpoint_charge_partition_extrema({1,3,5,1}); assert(q[1].second-q[1].first==4);
}
~~~

## 成立する理由

列全体の両端は常に費用に入り、隣接位置の間を切るとその両側の値が一度ずつ追加される。切れ目は独立に選べるため、隣接和の大きい順・小さい順の累積だけでよい。

**関連問題：** [LC2551](https://leetcode.com/problems/put-marbles-in-bags/)
