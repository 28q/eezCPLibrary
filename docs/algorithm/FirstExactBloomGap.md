---
title: 両端だけ咲いた指定幅の隙間が初めて現れる日
documentation_of: ../../daily/algorithm/FirstExactBloomGap.hpp
---

毎日、それまで空いていた位置に花が一つ咲く。左右の端が開花済みで、その間にちょうど $K$ 個の未開花位置が連続する組が初めて生じる日を求める。

## API

`eez::daily::first_exact_bloom_gap(order,k)`

1始まりの最初の日と、条件を満たす両端の位置。存在しなければ `nullopt`。 入力は位置 $0,\ldots,N-1$ の順列。端点は0始まり。$K$ は非負で、同じ日のどれか一組を返す。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/FirstExactBloomGap.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=first_exact_bloom_gap({0,2,1},1); assert(p && p->day==2 && p->left==0 && p->right==2);
}
~~~

## 成立する理由

新しい組の両端の片方は、今咲いた点でなければならない。そこから順序集合内の直近の左右の点を見れば、間がすべて未開花かつ幅がちょうど $K$ か判定できる。

**関連問題：** [LC683](https://leetcode.com/problems/k-empty-slots/)
