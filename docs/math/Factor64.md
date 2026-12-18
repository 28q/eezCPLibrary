---
title: 64ビット素数判定・素因数分解・約数列挙
documentation_of: ../../daily/math/Factor64.hpp
---

符号なし64ビット整数に対して素数かを判定する。正の整数なら素因数分解と正の約数の列挙も行う。
C++20 と GCC / Clang の符号なし128ビット整数拡張を使います。SIMD は不要です。

## API

`eez::daily` 名前空間にあります。

- `is_prime_64(n)`：素数なら true。0 と 1 は false。判定は決定的で、乱数は使いません。
- `factorize_64(n, seed)`：素因数を `vector<uint64_t>` で昇順に返す。例えば $60$ は `{2,2,3,5}`。素因数を指数の組にまとめるAPIではない。1の結果は空。
- `divisors_64(n, seed)`：正の約数を重複なく昇順に返す。1と $n$ を含む（$n=1$ では `{1}` のみ）。

`n` / `seed` は `uint64_t` です。分解・列挙は `n=0` で `std::invalid_argument` を送出します。
`seed` の既定値は固定で、変えると分解時の探索経路が変わる。素因数や約数の内容が近似になるわけではなく、結果は昇順で同じ。

```cpp
#include "daily/math/Factor64.hpp"
#include <cassert>
#include <cstdint>
#include <vector>

int main() {
    using namespace eez::daily;
    assert(is_prime_64(18446744073709551557ULL));
    const std::vector<std::uint64_t> factors{2, 2, 3, 5};
    assert(factorize_64(60) == factors);
    assert(divisors_64(60).size() == 12);
}
```

## アルゴリズム

小さい素数で試し割りした後、Miller–Rabin 法を最初の12素数を底として実行します。
この12底すべてに対する最小の強擬素数は2の64乗を超えます。
素数判定は 64 ビット全域で決定的。$n\ge2$ で $O(\log n)$ 回の剰余演算、0・1は定数時間。

合成数は Brent 法による Pollard の ρ 法で分割します。
複数歩分の差を掛けてから GCD を取り、GCD が合成数自体になったときは直前の区間を1歩ずつ調べます。
失敗した探索はパラメータを変えてやり直すため、分解の最悪実行時間や一定回数での打ち切りは保証しない。
約数列挙は分解に加え、約数の個数を d として O(d log d) 時間・O(d) メモリです。

参考：[Sorenson・Webster](https://arxiv.org/abs/1509.00864)、
[Brent](https://maths-people.anu.edu.au/brent/pub/pub051.html)。
検証：[Factorize](https://judge.yosupo.jp/problem/factorize)、
[Primality Test](https://judge.yosupo.jp/problem/primality_test)。
