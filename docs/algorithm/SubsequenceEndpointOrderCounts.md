---
title: 部分列の両端の大小関係別に選択数を数える
documentation_of: ../../daily/algorithm/SubsequenceEndpointOrderCounts.hpp
---

整数列から長さ 2 以上の部分列を選ぶ。最初の値と最後の値の関係が「小さい・等しい・大きい」の各場合の添字選択数を求める。

## API

`eez::daily::subsequence_endpoint_order_counts(values)`

3 種類の個数を {小,等,大} 順に法 998244353 で返す。 同値も添字ごとに別扱い。空列・単一項からは対象となる部分列は作れない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/SubsequenceEndpointOrderCounts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=subsequence_endpoint_order_counts({1,2,1}); assert((q==std::array<int,3>{1,2,1}));
}
~~~

## 成立する理由

両端 $i<j$ が決まれば中間の選択数は $2^{j-i-1}$。左端側の逆べき重みを値順の Fenwick 木に蓄積しておき、右端ごとに 3 種類へ配る。

**関連問題：** [ABC221E](https://atcoder.jp/contests/abc221/tasks/abc221_e)
