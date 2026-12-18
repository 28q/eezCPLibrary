---
title: 巨大指数を含む疎多項式
documentation_of: ../../daily/fps/SparsePolynomial.hpp
---

指数と係数の組で与えられる疎多項式に対して、値の評価と、必要な次数までの多項式積を求める。

## API

- `SparsePolynomial<T>(terms,zero,one)`：可換環の係数と符号なし64ビット指数。重複指数を足し、零係数は除く。
- `terms()` は指数昇順の組を返す。`evaluate(x)` は指数の差を累乗するHorner法。
- `a.multiply(b,max_degree)` は指定次数を超える項を捨てる。上限なしで指数和が64ビットを超える場合は例外。

## 計算量

項数を $N,M$ とする。評価は $O(N\log(E+1)+N)$（$E$ は最大指数）。積は次数以下にある組の数を $L$ として $O((L+S)\log(S+1))$（$S=\min(N,M)$）、一時領域は $O(S)$。

~~~cpp
#include "daily/fps/SparsePolynomial.hpp"
#include "daily/math/ModInt.hpp"
#include <cassert>
int main() {
    using F=eez::daily::ModInt<101>;
    std::vector<std::pair<std::uint64_t,F>> a;
    a.emplace_back(0,1);a.emplace_back(1000000000000ULL,2);
    const eez::daily::SparsePolynomial<F> p(a,0,1);
    const auto q=p.multiply(p,1000000000000ULL);
    assert(q.terms().size()==2 && q.terms()[1].second==F(4));
}
~~~
