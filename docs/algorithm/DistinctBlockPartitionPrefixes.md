---
title: 各区間の値が互いに異なる連続分割の個数
documentation_of: ../../daily/algorithm/DistinctBlockPartitionPrefixes.hpp
---

整数列を空でない連続区間に分割する。各区間内で同じ値を二度使わない分割方法数を、すべての接頭辞について求める。

## API

`eez::daily::distinct_block_partition_prefixes(a,mod)`

添字 $i$ は長さ $i$ の接頭辞の分割数。指定した正の法を用いる。 ラベルは任意の int。空の接頭辞の分割は一通り。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/DistinctBlockPartitionPrefixes.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert((distinct_block_partition_prefixes({1,2,1},100)==std::vector<int>{1,1,2,3}));
}
~~~

## 成立する理由

各右端に対し、値の最終出現位置を用いると重複のない開始位置全体が区間で得られる。最後の区間より前の方法数をこの区間上で足し、累積和で一括計算する。

**関連問題：** [ABC017D](https://atcoder.jp/contests/abc017/tasks/abc017_4)
