---
title: 既存値を避けて正の異なる K 値を追加する
documentation_of: ../../daily/algorithm/MinimumFreshLabelSum.hpp
---

多重集合の既存値に含まれない正整数を、互いに重ならないよう $K$ 個追加する。 追加した値の合計の最小を求める。

## API

名前空間は `eez::daily`。`minimum_fresh_positive_sum(occupied,k)`。入力の重複や 0 は無視できる。答えが 64 bit を超えると `overflow_error`。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/MinimumFreshLabelSum.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(minimum_fresh_positive_sum(A{1,4,4,0},3)==10);
}
~~~

## 正当性と計算量

空いている小さい値を先に取る交換で合計は増えない。既存値の整列列を走査して、空き区間から必要数だけ一括で採用する。等差数列の和は偶数因子を先に割り、オーバーフローは加算前に検査する。

既存個数 $N$ に対して時間 $O(N\log N)$、追加空間 $O(N)$。$K$ 回のループは不要。
