---
title: 列の端から同じ和になる二個ずつをできるだけ多く消す
documentation_of: ../../daily/algorithm/SameCostEndPairRemoval.hpp
---

先頭二個・末尾二個・各端一個のいずれかを消去できる。毎回消す二数の和が同じになる手順の最大回数を求める。

## API

`eez::daily::same_cost_end_pair_removal(a)`

最大手数。二個未満なら 0。 要素の符号は任意。和は 64 bit で比較する。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間 $O(N^2)$、補助領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/SameCostEndPairRemoval.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(same_cost_end_pair_removal({3,2,1,2,3,4})==3);
}
~~~

## 成立する理由

使える和は最初に消す三通りのいずれかで決まる。和を固定し、残っている元の区間の左右端から合法な二個を消して得られる最良値を計算する。長さが 2 小さい区間の層だけを持てばよい。

**関連問題：** [LC3040](https://leetcode.com/problems/maximum-number-of-operations-with-the-same-score-ii/)
