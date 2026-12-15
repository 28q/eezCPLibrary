---
title: 64ビット素数判定・素因数分解・約数列挙
documentation_of: ../../daily/math/Factor64.hpp
---

符号なし64ビット整数を対象に、素数判定・素因数分解・約数列挙を行います。
C++20 と GCC / Clang の符号なし128ビット整数拡張を使います。SIMD は不要です。

## API

`eez::daily` 名前空間にあります。

- `is_prime_64(n)`：素数なら true。0 と 1 は false。判定は決定的で、乱数は使いません。
- `factorize_64(n, seed)`：素因数を重複込みで昇順に返します。1 の結果は空です。
- `divisors_64(n, seed)`：正の約数を昇順に返します。1 の結果は `{1}` です。

`n` / `seed` は `uint64_t` です。分解・列挙は `n=0` で `std::invalid_argument` を送出します。
`seed` は省略でき、分解の探索経路だけを変えます。結果はどの seed でも同じです。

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
判定の剰余演算回数は O(log n) です。

合成数は Brent 法による Pollard の ρ 法で分割します。
複数歩分の差を掛けてから GCD を取り、GCD が合成数自体になったときは直前の区間を1歩ずつ調べます。
失敗した探索はパラメータを変えてやり直すため、分解の最悪実行時間は保証しません。
約数列挙は分解に加え、約数の個数を d として O(d log d) 時間・O(d) メモリです。

参考：[Sorenson・Webster](https://arxiv.org/abs/1509.00864)、
[Brent](https://maths-people.anu.edu.au/brent/pub/pub051.html)。
検証：[Factorize](https://judge.yosupo.jp/problem/factorize)、
[Primality Test](https://judge.yosupo.jp/problem/primality_test)。
