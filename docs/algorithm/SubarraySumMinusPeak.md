---
title: 区間和から最大要素一個を除いた値を最大化する
documentation_of: ../../daily/algorithm/SubarraySumMinusPeak.hpp
---

整数列から非空連続区間を選び、その総和から最大要素を一度引く。得点最大の区間を求める。

## API

`eez::daily::subarray_sum_minus_peak(a)`

最大得点と半開区間。空列なら nullopt。 値は任意の int。最大が複数あっても一個だけ除く。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/SubarraySumMinusPeak.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=subarray_sum_minus_peak({-3,2,9,-1,4}); assert(q && q->score==5);
}
~~~

## 成立する理由

最も右の最大要素を代表とし、各代表が有効な左端・右端範囲を単調スタックで求める。区間和の最大化には、左境界の累積和が最小・右境界の累積和が最大になる組を独立に選べばよい。

**関連問題：** [CF1359D](https://codeforces.com/contest/1359/problem/D)
