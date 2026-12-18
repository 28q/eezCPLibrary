---
title: 剰余からの有理数復元
documentation_of: ../../daily/math/RationalReconstruction.hpp
---

剰余 $r$ と法 $m$、上下限 $A,B$ に対して、$a\equiv rb\pmod m$ を満たす既約分数 $a/b$ を求める。

## API

- `reconstruct_rational(r,m,A,B)`：$|a|\le A$、$1\le b\le B$、$\gcd(a,b)=1$ を満たす解を返す。存在しなければ `std::nullopt`。
- $1\le m\le2^{63}-1$、$B\ge1$、$2AB<m$ が必要。条件外は例外。
- $r$ は $m$ で自動的に剰余化する。

## 計算量

ユークリッド互除法で余りが $A$ 以下になる位置を探し、既約性と分母上限を調べる。$O(\log(m+1))$ 回の整数演算、$O(1)$ 領域。

~~~cpp
#include "daily/math/RationalReconstruction.hpp"
#include <cassert>
int main() {
    const auto x = eez::daily::reconstruct_rational(34,101,2,3);
    assert(x && x->numerator == 1 && x->denominator == 3);
}
~~~
