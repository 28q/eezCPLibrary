---
title: 取り除くごとに残る値域幅を足して最小化する
documentation_of: ../../daily/algorithm/RangeWidthPeeling.hpp
---

値の多重集合から 1 個ずつ取り除く。各手の費用はその手の直前の最大値と最小値の差。 空にする総費用の最小値を求める。

## API

名前空間は `eez::daily`。`minimum_peeling_width_sum(values,n_limit=6000)`。上限超は `length_error`、空・1 個は 0。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/RangeWidthPeeling.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(minimum_peeling_width_sum(A{1,3,10})==11);
}
~~~

## 正当性と計算量

逆に品を一つずつ加え、各接頭集合の幅を足すと考える。次に外側の値を加える前に、その値までの間に未採用の値があればそれを先に移しても、元々の順序に追いつくまでのどの幅も大きくならない。従って整列上の区間を 1 個ずつ広げる最適順がある。区間 DP は両端の一方を最後に足した場合の小さい方に現在幅を足す。1 次元の表に詰められる。

品数 $N$ として時間 $O(N^2)$、追加空間 $O(N)$。
