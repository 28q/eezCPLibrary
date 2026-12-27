---
title: 時間減衰と参加数補正を持つ部分列スコアを最大化する
documentation_of: ../../daily/algorithm/DiscountedSubsequenceRating.hpp
---

時系列の成績から順序を保って一つ以上を選ぶ。新しい成績ほど重い幾何減衰の加重平均から、選択数 $k$ による $P/\sqrt{k}$ を引いた最大スコアを求める。

## API

`eez::daily::discounted_subsequence_rating(values,decay=0.9L,penalty=1200.L)`

最適スコアと選択数を返す。全項が負でも空列は選べない。 非空 int 列、有限 $0\le d\le1$ および $0\le P\le10^{12}$。浮動小数点同値では先に走査する小さい $k$ を残す。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N^2)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/DiscountedSubsequenceRating.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=discounted_subsequence_rating({100}); assert(q.count==1 && q.rating==-1100);
}
~~~

## 成立する理由

選択数 $k$ を固定すると分母と補正は一定。次の値 $v$ を加える操作は分子を $dS+v$ にする単調写像なので、各個数では最大分子だけ保持すればよい。

**関連問題：** [ABC327E](https://atcoder.jp/contests/abc327/tasks/abc327_e)
