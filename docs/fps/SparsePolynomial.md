---
title: 巨大指数を含む疎多項式
documentation_of: ../../daily/fps/SparsePolynomial.hpp
---

指数と係数の組で与えられる疎多項式に対して、指定点での値と、指定次数以下に打ち切った多項式積を求める。

## API

- `eez::daily::SparsePolynomial<T>(terms,zero,one)`：`Term=std::pair<uint64_t,T>` の列を受け取る。組は指数・係数の順。可換環の係数を使い、同じ指数の係数を足し、零係数は除く。
- `terms()` は保存済みの組の指数昇順の参照。`evaluate(x)` は指数の差を累乗する Horner 法。零多項式は空の項列で、評価値は `zero`。
- `a.multiply(b,max_degree)` は次数上限を超える組を係数積を取る前に捨てる。残す次数は閉区間 $$[0,\mathrm{max\_degree}]$$。
  上限を省略すると、非空両辺の最大指数和が `uint64_t` を超えた時点で `overflow_error`。係数の相殺や零因子により後で消える可能性は考慮しない。

## 計算量

構築は、入力の組が $P\ge2$ 個なら $O(P\log P)$ 時間。
正規化後の項数を $N,M$ とする。評価は最大指数 $E$ に対して $E\ge2$ なら $O(N\log E)$、$E\le1$ なら $O(N)$。零多項式は定数時間。
積は次数上限以下の項の組の数を $L$ として $O((L+S)\log S)$ 時間（$S=\min(N,M)\ge2$）、出力を除く追加領域は $O(S)$。$S=1$ なら $O(L)$ 時間。$S=0$ または $S=1,L=0$ なら定数時間。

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
