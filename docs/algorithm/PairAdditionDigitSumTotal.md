---
title: 全順序対の和の桁和を、桁ごとの繰上がり数から合計する
documentation_of: ../../daily/algorithm/PairAdditionDigitSumTotal.hpp
---

非負整数列が与えられる。同じ添字も含む全順序対 $(i,j)$ の和 $a_i+a_j$ を指定基数で表し、各桁の和を計算する。 全順序対の桁和の総和を返す。

## API

`pair_addition_digit_sum_total(values,base=10)`。$2\le base\le36$、各値 $10^{15}$ 以下、100万件以下。空入力は0。

~~~cpp
#include "daily/algorithm/PairAdditionDigitSumTotal.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint64_t> a{5,9}; assert(pair_addition_digit_sum_total(a)==20);
}
~~~

## 正当性と計算量

繰り上がり一回につき、二つの元の桁和の総和は $b-1$ 減る。桁境界 $p=b^t$ に入る繰り上がりは $(a_i\bmod p)+(a_j\bmod p)\ge p$ と同値。剰余列の昇順に二本ポインタで該当順序対を数え、各桁の減少分を引く。

桁数 $D$ として時間 $O(DN\log N)$、空間 $O(N)$。
