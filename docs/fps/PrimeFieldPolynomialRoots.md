---
title: 素体上の多項式の根
documentation_of: ../../daily/fps/PrimeFieldPolynomialRoots.hpp
---

素体 $\mathbf F_p$ 上の非零多項式 $f$ に対して、$f(x)=0$ を満たす元を重複なしで求める。

## API

- `prime_field_polynomial_roots<P>(f,rng)`：法 `P` は素数とする。係数列は低次順の `ModInt<P>`。
- 根を昇順の標準剰余で返す。定数の非零多項式では空、零多項式は例外。
- `rng` は標準の一様乱数エンジン。乱数は分割に使い、得られる根集合は正確。

## 計算量

$x^p-x$ との最大公約数で一次因子だけを残す。長除算と乱択分割により次数 $N$ で期待 $O((N+1)^2\log p)$ 体演算、$O(N+1)$ 領域。小さい $p\le64$ では全点を直接評価する。

~~~cpp
#include "daily/fps/PrimeFieldPolynomialRoots.hpp"
#include <cassert>
#include <random>
int main() {
    std::mt19937_64 rng(10);
    using F=eez::daily::ModInt<101>;
    const std::vector<F> f{-1,0,1};
    auto r=eez::daily::prime_field_polynomial_roots<101>(f,rng);
    assert(r.size()==2 && r[0]==1 && r[1]==100);
}
~~~
