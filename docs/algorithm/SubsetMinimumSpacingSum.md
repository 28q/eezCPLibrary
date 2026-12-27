---
title: 指定個数の全選び方について最小の値間隔を合計する
documentation_of: ../../daily/algorithm/SubsetMinimumSpacingSum.hpp
---

整数列から相異なる $K$ 添字を選ぶ。選んだ値の全ペアの差の絶対値の最小を、その選び方全体で合計する。

## API

`eez::daily::subset_minimum_spacing_sum(a,k)`

答えを $10^9+7$ で割った値。 $2\le K\le N$。等値のペアを含む選び方は 0。$N$ が数十程度に適する。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N^2\log N+DNK)$ 時間、$O(N^2)$ 空間。$D$ は異なる正のペア差の個数。

## 使用例

~~~cpp
#include "daily/algorithm/SubsetMinimumSpacingSum.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(subset_minimum_spacing_sum({1,2,3,4},3)==4);
}
~~~

## 成立する理由

整列すると最小差は隣接ペアに現れる。各正の差 $g$ に対し、間隔をすべて $g$ 以上に保つ組合せを、選択数・最終要素別の DP と累積和で数える。直前のしきい値からの増分を掛けて足すと各組合せは自身の最小差だけ寄与する。

**関連問題：** [LC3098](https://leetcode.com/problems/find-the-sum-of-subsequence-powers/)
