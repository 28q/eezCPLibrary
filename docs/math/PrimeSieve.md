---
title: 素数篩・最小素因数
documentation_of: ../../daily/math/PrimeSieve.hpp
---

非負整数の上限 $N$ に対して、$N$ 以下の素数列と最小素因数の表を求める。
篩を使い、同じ範囲で素因数分解・オイラーのトーシェント関数・メビウス関数も求められる。

## API

- `eez::daily::PrimeSieve(N)`：区間 $[0,N]$ の線形篩を構築する。$N>0$ で時間・空間は $O(N)$。$N=0$ も有効。
- `limit()`：$N$ を返す。
- `primes()`：昇順の素数列を参照で返す。コピーを除いて $O(1)$。
- `is_prime(x)`, `least_factor(x)`：$0\leq x\leq N$ に対して素数判定・最小素因数。各 $O(1)$。
  0と1は素数ではない。`least_factor(0)=0`、`least_factor(1)=1` は呼び出せる範囲にある場合の規約。
- `factorize(x)`：$1\leq x\leq N$ に対して、素因数と指数を組 $(p,e)$ として、同じ素因数をまとめて $p$ の昇順で返す。$x=1$ なら空。
  時間は素因数の重複込みの個数に比例し、$x\geq 2$ で $O(\log x)$。
- `totients()`, `mobius()`：$[0,N]$ の関数値の配列を新たに構築する。各 $O(N)$ 時間・追加空間。
  正の整数で通常の $\varphi,\mu$ に従い、添字 $0$ は両方 $0$ とする。

## 制約

- 上限と値は `uint32_t`。$N+1$ 個の最小素因数と素数列を保持するため、上限は型だけでなく利用可能メモリにも依存する。配列上限を超えれば `length_error`。
  一部分の素数だけを列挙するなら `SegmentedPrimeSieve` を使える。
- 照会値の範囲は呼び出し側の条件。範囲外に例外や特殊値を返す保証はない。
- `primes()` の参照は元の篩を破棄・移動した後は使わない。

~~~cpp
#include <cassert>
#include "daily/math/PrimeSieve.hpp"

int main() {
    const eez::daily::PrimeSieve s(100);
    assert(s.primes().size() == 25);
    assert(s.is_prime(97) && s.least_factor(91) == 7);
    const auto f = s.factorize(84); // 2^2 * 3 * 7
    assert(f.size() == 3 && f[0].first == 2 && f[0].second == 2);
    assert(s.totients()[12] == 4 && s.mobius()[30] == -1);
}
~~~
