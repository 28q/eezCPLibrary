---
title: 未知の選択順で同ラベル H 個の組を K 組保証する抽出数
documentation_of: ../../daily/algorithm/GuaranteedMonochromeDraws.hpp
---

色別在庫がある。中を見ずに何個か引き、各色から同色 $H$ 個組をいくつでも作れる。 任意の引き方で合計 $K$ 組を保証する最少取得数を求める。

## API

名前空間は `eez::daily`。`guaranteed_monochrome_groups(stock,h,k)`。$H=0$ は `invalid_argument`。全在庫でも足りなければ `nullopt`。$K=0$ は 0。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/GuaranteedMonochromeDraws.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(guaranteed_monochrome_groups(A{3,4},2,2)==5);
}
~~~

## 正当性と計算量

作れる組が $K-1$ 以下となる最悪の取得数を最大化し、1 を足す。各色からまず $H-1$ 個までを組数 0 で取れる。在庫 $f=qH+r$ ($q>0$) の色でさらに許容する各 1 組は、最初の $q-1$ 回の限界増分が $H$、最後の 1 回が $r+1$。各色で増分は非増加なので、最大のものから合計 $K-1$ 回採るのが最悪。

色数 $D$ として時間 $O(D\log D)$、追加空間 $O(D)$。
