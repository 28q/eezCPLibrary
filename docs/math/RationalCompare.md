---
title: 有理数の厳密比較
documentation_of: ../../daily/math/RationalCompare.hpp
---

分母が零でない符号付き64ビット整数 $a,b,c,d$ に対して、$a/b$ と $c/d$ の大小関係を求める。

## API

- `rational_compare(a,b,c,d)`：左が小さいなら `-1`、等しいなら `0`、大きいなら `1`。
- 負の分母や最小の符号付き64ビット整数も扱う。分母が零なら `std::invalid_argument`。

## 計算量

整数部分が等しければ余りの逆数を比べる。比較は交差積を使わず、$O(\log U)$ 回の整数除算、$O(1)$ 追加領域。ここで $U$ は分母の絶対値の最大値に2を足したもの。

~~~cpp
#include "daily/math/RationalCompare.hpp"
static_assert(eez::daily::rational_compare(-2,-3,3,4) == -1);
static_assert(eez::daily::rational_compare(-2,4,1,-2) == 0);
int main() {}
~~~
