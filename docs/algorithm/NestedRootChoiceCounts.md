---
title: 直前値の平方根以下を選び続ける列の個数を求める
documentation_of: ../../daily/algorithm/NestedRootChoiceCounts.hpp
---

正整数 $X$ から始め、現在値 $y$ に対して $1\le z\le\lfloor\sqrt y\rfloor$ を選んで次項にする。以後ずっと 1 になるまでの異なる選択列数を、複数の開始値で求める。

## API

`eez::daily::NestedRootChoiceCounts(max_x)`

count(x) は厳密な uint64_t 個数。1 の後の強制遷移は選び方を増やさない。 $1\le x\le max\_x$。答えが uint64_t を超えると overflow_error。整数平方根は浮動小数点近似後に整数除算で補正する。

**計算量：** 構築 $O(M^{1/4})$ 時間・空間、各問 $O(X^{1/4})$ 時間（$M=max\_x$、64 ビット整数）。

## 使用例

~~~cpp
#include "daily/algorithm/NestedRootChoiceCounts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    NestedRootChoiceCounts q(100); assert(q.count(16)==5 && q.count(1)==1);
}
~~~

## 成立する理由

$f(1)=1$、$f(x)=\sum_{z\le\sqrt x}f(z)$。各 $f(z)$ は $\lfloor\sqrt z\rfloor$ が等しい区間で一定なので、その区間長と事前計算した累積和の積を足す。

**関連問題：** [ABC243G](https://atcoder.jp/contests/abc243/tasks/abc243_g)
