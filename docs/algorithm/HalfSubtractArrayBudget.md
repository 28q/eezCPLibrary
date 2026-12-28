---
title: 切り上げ半減と条件付き定数減算の回数上限で配列和を最小化する
documentation_of: ../../daily/algorithm/HalfSubtractArrayBudget.hpp
---

非負列の各項に、切り上げ半減と $K$ 以上なら $K$ 減らす操作を、それぞれその項に一度まで適用できる。操作ごとの全体回数上限を守って総和を最小にする。

同じ操作の目録項目は [半減と定額値引きの併用](OrderedDualDiscounts.hpp.html) に統合しました。この案内と既存の関数は引き続き利用できます。

## API

`eez::daily::half_subtract_array_budget(a,k,halves,subs)`

操作後の最小総和を int64_t で返す。両方使える項では順序も選ぶ。 要素・定数・操作予算は非負 int。予算は $N$ に丸めてよい。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N(H+1)(S+1))$ 時間、$O((H+1)(S+1))$ 空間。$H,S$ は二つの予算。

## 使用例

~~~cpp
#include "daily/algorithm/HalfSubtractArrayBudget.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(half_subtract_array_budget({2,8,3,19,3},3,1,1)==23);
}
~~~

## 成立する理由

各項の操作は他項に影響しない。未使用・片方・両方の最良削減量を計算し、二つの回数予算に対するナップサック DP で合計削減量を最大化する。

**関連問題：** [LC3366](https://leetcode.com/problems/minimum-array-sum/)
