---
title: 長さが K 以上の連続値列にすべて分ける
documentation_of: ../../daily/algorithm/MinimumLengthStreakPacking.hpp
---

非負整数の多重集合を、長さが $K$ 以上で隣接項が 1 増える列に分割する。各列の長さは異なってよい。 全個体を使い切れるか判定する。

## API

名前空間は `eez::daily`。`long_streak_decomposition(values,k)`。幅 0 は `false`。ちょうど $K$ 個ずつ取る問題ではない。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/MinimumLengthStreakPacking.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(long_streak_decomposition(A{1,2,3,3,4,4,5,6},3));
}
~~~

## 正当性と計算量

最小の未割当値 $x$ を扱うとき、直前 $x-1$ で終わる完成済みの列があればそこへ足す。$x$ が別列を開始していた解があっても、その列を $x-1$ の後につなげられる。既存列が無ければ少なくとも $K$ 個の連続値からなる新列の予約が必須。これを繰り返せば必要十分。

要素数 $N$ として時間 $O(N\log N)$、追加空間 $O(N)$。
