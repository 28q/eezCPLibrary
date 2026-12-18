---
title: 商列における素数の重み付き累積和
documentation_of: ../../daily/math/PrimeFloorTable.hpp
---

## 問題

整数 $N\ge 0$ と完全乗法的な重みに対して、$1\le i\le N$ の相異なる商 $v=\lfloor N/i\rfloor$ ごとに、$v$ 以下の素数の重みの和を求める。

## API

`eez::daily::PrimeFloorTable<T>(n, zero, weight, prefix2, max_entries=4'000'000)` で構築します。
n と照会値は `uint64_t`、T は重みの係数型で、加減算・乗算が必要です。係数型そのものではなく、異なる整数に対する重みの付け方が完全乗法的である必要があります。
`weight(k)` は重み w(k)、`prefix2(v)` は 2 から v までの重みの累積和を返してください。
`w(a*b)=w(a)*w(b)` が任意の正整数 a,b で必要です。互いに素な場合だけの乗法性では使えません。

- `size()`：表に格納する正の商の個数。
- `quotient_at(i)`：降順で第 i 番目（0-index）の商。
- `at(v)`：v 以下の素数の重み和。正の商でない v や添字範囲外は `std::out_of_range` です。
  `at(0)` は格納件数に含まれない特例で `zero`（加法単位元）を返します。$N\ge1$ では `at(1)` も `zero`。$N=0$ では表は空です。
- `prime_count(n, max_entries=4'000'000)`：全ての重みを1とした場合の、n 以下の素数の個数。
- 表が予算を超える場合は割り当て前に `std::length_error` を送出します。

```cpp
#include "daily/math/PrimeFloorTable.hpp"
#include <cassert>
#include <cstdint>

int main() {
    using U = std::uint64_t;
    const eez::daily::PrimeFloorTable<U> table(100, 0,
        [](U p) { return p; },
        [](U v) { return v*(v+1)/2-1; }); // この小さい例での 2+...+v
    assert(table.at(100) == 1060);
    assert(table.at(10) == 17 && table.at(0) == 0);
    assert(eez::daily::prime_count(100) == 25);
}
```

## アルゴリズムと計算量

全整数の重み和から始め、小さい素数 p から順に、最小素因数が p となる合成数の重みを引きます。
v が p² 以上のとき、差し引く重みは `w(p)*(g(floor(v/p))-g(p-1))` です。
v が商なら `floor(v/p)` も商であり、v を降順に更新すれば同じ段の更新前の値を参照できます。
素数の判定には別の篩を使うため、係数環で重みが0になる場合でも正しく動作します。

メモリは O(√n)、時間は O(n^(3/4)) 環演算と、各商の `prefix2`・各小素数の `weight` の計算時間です。
構築後の照会は O(1) です。係数環での除算は不要です。

検証：[Counting Primes](https://judge.yosupo.jp/problem/counting_primes)。
重み付きの各商の照会は別のエラトステネスの篩と比較します。
