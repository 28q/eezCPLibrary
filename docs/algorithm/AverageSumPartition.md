---
title: 区間平均の合計を最大にする分割を復元する
documentation_of: ../../daily/algorithm/AverageSumPartition.hpp
---

整数列を空でない連続区間に分割し、その区間平均の総和を最大化する。ちょうど $K$ 個、または高々 $K$ 個の条件を選べる。

## API

`eez::daily::average_sum_partition(values,k,at_most=false)`

最大の平均和と 0・N を含む分割境界を返す。負の値も許す。 非空では $1\le K\le N$。空入力は K=0 のみ。評価は long double で行い、近い値の順序は丸めに依存する。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(KN^2)$ 時間、復元込み $O(KN)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/AverageSumPartition.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=average_sum_partition({9,1,2,3,9},3); assert(q.score==20);
}
~~~

## 成立する理由

末尾区間の左端を試し、残りを一つ少ない区間数で最適に分割する。累積和で区間平均を定数時間にし、前状態の境界を記録して分割を戻す。

**関連問題：** [LC813](https://leetcode.com/problems/largest-sum-of-averages/)
