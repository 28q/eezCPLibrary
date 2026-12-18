---
title: 有理数の厳密比較
documentation_of: ../../daily/math/RationalCompare.hpp
---

分母が零でない符号付き64ビット整数 $a,b,c,d$ に対して、$a/b$ と $c/d$ の大小関係を求める。

## API

- `eez::daily::rational_compare(a,b,c,d)`：各項は `std::int64_t`。左が小さい・等しい・大きい場合にそれぞれ `-1`、`0`、`1` を返す。分数の約分は不要。
- 負の分母や最小の符号付き64ビット整数も扱う。分子が0なら分母の符号にかかわらず0。無限大を表す番兵（分母0）は扱わない。分母が零なら `std::invalid_argument`。

## 計算量

整数部分が等しければ余りの逆数を比べる。比較は交差積を使わず、$O(\log U)$ 回の整数除算、$O(1)$ 追加領域。ここで $U$ は分母の絶対値の最大値に2を足したもの。

~~~cpp
#include "daily/math/RationalCompare.hpp"
static_assert(eez::daily::rational_compare(-2,-3,3,4) == -1);
static_assert(eez::daily::rational_compare(-2,4,1,-2) == 0);
int main() {}
~~~
