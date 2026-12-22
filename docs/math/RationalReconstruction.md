---
title: 剰余からの有理数復元
documentation_of: ../../daily/math/RationalReconstruction.hpp
---

## 問題

剰余 $r$ と法 $m$、分子の絶対値上限 $A$、分母の上限 $B$ に対して、$a\equiv rb\pmod m$ を満たす既約分数 $a/b$ を求める。

## API

- `reconstruct_rational(r,m,A,B)`：$|a|\le A$、$1\le b\le B$、$\gcd(a,b)=1$ を満たす唯一の解を `ReconstructedFraction{numerator,denominator}` で返す。存在しなければ `std::nullopt`。
  分子は `int64_t`、分母は正の `uint64_t`。分子0の既約形は $0/1$。
- $1\le m\le2^{63}-1$、$B\ge1$、$2AB<m$ が必要。これらは一意性のための前提条件で、違反は `std::invalid_argument`。
- $r,m,A,B$ は `uint64_t`。$r$ は $m$ で自動的に剰余化する。負の剰余の代表値は非負に正規化してから渡す。

## 計算量

ユークリッド互除法で余りが $A$ 以下になる位置を探し、既約性と分母上限を調べる。$m\ge2$ なら $O(\log m)$ 回の整数演算（$m=1$ なら定数回）、領域 $O(1)$。

~~~cpp
#include "daily/math/RationalReconstruction.hpp"
#include <cassert>
int main() {
    const auto x = eez::daily::reconstruct_rational(34,101,2,3);
    assert(x && x->numerator == 1 && x->denominator == 3);
}
~~~
