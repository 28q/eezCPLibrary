---
title: 左右の和が別々の下限以上となる分配を数える
documentation_of: ../../daily/algorithm/LowerBoundedLabeledBipartitions.hpp
---

非負整数列の各項を左か右へ配り、左右の和がそれぞれ $L,R$ 以上となる割当ての個数を求める。

## API

`eez::daily::lower_bounded_labeled_bipartitions(a,left,right)`

位置を区別し、結果を 1000000007 で割った余りを返す。 入力と両下限は非負。下限0の側は空でもよい。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $B=\max(L,R)$ として $O(N\max(1,B))$ 時間、$O(B)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/LowerBoundedLabeledBipartitions.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(lower_bounded_labeled_bipartitions({1,2,3,4},4,4)==6);
}
~~~

## 成立する理由

全体の和が下限和未満なら不可能。それ以外では左不足と右不足が同時に成立しない。低い和だけの部分集合 DP でそれぞれを全割当て数から引く。

**関連問題：** [LC2518](https://leetcode.com/problems/number-of-great-partitions/)
