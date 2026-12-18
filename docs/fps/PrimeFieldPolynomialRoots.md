---
title: 素体上の多項式の根
documentation_of: ../../daily/fps/PrimeFieldPolynomialRoots.hpp
---

素体 $\mathbf F_p$ 上の非零多項式 $f$ に対して、$f(x)=0$ を満たす元を重複なしで求める。

## API

- `prime_field_polynomial_roots<P>(f,rng)`：法 `P` は素数とする（この関数は素数性を検査しない）。係数列は低次順の `vector<ModInt<P>>`。
- 根を昇順の標準剰余の `vector<uint32_t>` で返す。末尾のゼロ係数は取り除いて扱う。
  定数の非零多項式では空、不正な零多項式（空配列を含む）では `std::invalid_argument`。
- `rng` は標準の一様乱数エンジン。乱数は分割に使い、得られる根集合は正確。ただし、同じ分割候補を繰り返す乱数源などに対して終了時間は保証しない。

## 計算量

$x^p-x$ との最大公約数で一次因子だけを残す。長除算と乱択分割により次数 $N$ で期待 $O((N+1)^2\log p)$ 体演算、$O(N+1)$ 領域。これとは別に、末尾の0を取り除くため入力係数数に線形の時間がかかる。$p\le64$ では乱数を消費せず、全点を $O(p(N+1))$ 体演算で直接評価する（定数は特例処理）。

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
