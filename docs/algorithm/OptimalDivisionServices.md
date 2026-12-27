---
title: 決まった数で割る方法とダイスで割る方法から期待支払額を最小にする
documentation_of: ../../daily/algorithm/OptimalDivisionServices.hpp
---

残数 $n$ に対し、料金 $X$ で $A$ による床除算、または料金 $Y$ で一様六面ダイスの出目による床除算ができる。 残数を0にするまでの最小期待支払額を求める。

## API

`optimal_division_service(n,a,x,y)`。$n$ は64ビット非負整数、$2\le A\le6$、料金は32ビット非負整数。期待値は `long double`。

~~~cpp
#include "daily/algorithm/OptimalDivisionServices.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(optimal_division_service(2,2,3,100)==6);
}
~~~

## 正当性と計算量

固定割りの候補は $X+F(\lfloor n/A\rfloor)$。ダイス方針の自己ループ（出目1）を除くと候補は $(6Y+\sum_{d=2}^6F(\lfloor n/d\rfloor))/5$。自己ループ以外は常に小さい残数になるので、小さい残数の最適値を代入し二候補の小さい方をメモする。

訪問した異なる商の数 $S$ に対し時間 $O(S\log(S+2))$、空間 $O(S+\log(n+2))$。
