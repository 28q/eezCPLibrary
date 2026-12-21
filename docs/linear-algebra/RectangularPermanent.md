---
title: 長方形行列のパーマネント
documentation_of: ../../daily/linear-algebra/RectangularPermanent.hpp
---

`daily/linear-algebra/RectangularPermanent.hpp` は、各行から相異なる列を
1本ずつ選ぶ全方法について、選んだ成分の積を足し合わせます。
正方行列なら通常のパーマネントです。全成分に関する形式偏微分も、同時に計算できます。

## API

- `rectangular_permanent<T>(rows,cols,matrix,zero,one,with_gradient,work_budget)`：
  `matrix` は行優先の `span<const T>`。T は可換環で、割り算は不要です。
  `with_gradient` の既定は false、`work_budget` の既定は 2^26。
- 結果の `value` はパーマネント、`gradient` は全偏微分を行優先で
  並べたものです。偏微分を要求しなければ空です。
- 行数が0なら値は `one`。行数が列数より多ければ値と偏微分は全て `zero`。
  それ以外では列数63以下で、`rows * 2^cols <= work_budget` が必要です。
  上限超過は `length_error`、形と成分数の不一致は `invalid_argument`。

列の部分集合ごとの行和の積を、二項係数付きの包除原理で合計します。
偏微分は行の前方・後方積と、マスクの繰り上がりを使った集約で求めます。
時間は O(rows·2^cols+cols²) 回の環演算。追加領域は偏微分ありで
$O(\mathrm{rows}\cdot\mathrm{cols})$（非空の入力）、なしで $O(\mathrm{rows}+\mathrm{cols})$。2^cols 個の配列は作りません。

```cpp
#include <cassert>
#include "daily/linear-algebra/RectangularPermanent.hpp"

int main() {
    const int a[] = {1,2,3, 4,5,6};
    const auto r = eez::daily::rectangular_permanent<int>(2,3,a,0,1,true);
    assert(r.value == 58);        // (1+2+3)*(4+5+6) - (4+10+18)
    assert(r.gradient[0] == 11); // 二行目のうち、最初の列以外の和
}
```
