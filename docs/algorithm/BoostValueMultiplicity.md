---
title: 加算の予算内で一つの値の頻度を最大化する
documentation_of: ../../daily/algorithm/BoostValueMultiplicity.hpp
---

各手で任意の 1 要素を 1 増やせる。手数の上限 $B$ の下で、同じ整数をできるだけ多く集める。 達成可能な最大出現数を返す。

## API

名前空間は `eez::daily`。`largest_increment_multiplicity(values,budget)`。空なら 0。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/BoostValueMultiplicity.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(largest_increment_multiplicity(A{1,2,4},5)==3);
}
~~~

## 正当性と計算量

固定した目標値には、それ以下の近い値から順に合わせるのが最安。採用した値の最大まで目標を下げても損しないので、整列列の連続窓のみ調べればよい。窓の右端を上げると必要額が単調増加し、左端を進めると減少する。

要素数 $N$ として時間 $O(N\log N)$、追加空間 $O(N)$。
