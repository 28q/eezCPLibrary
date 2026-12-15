---
title: 冪剰余の出現指数・周期
documentation_of: //daily/math/ModularPowerOrbit.hpp
---

固定した底 a と法 m に対し、列 `1, a, a^2, … (mod m)` の任意の剰余が
どの指数で現れるかを調べます。a と m が互いに素でなくても使えます。

## API

`eez::daily::ModularPowerOrbit(a, m, max_babies=1'000'000)` で構築します。
整数引数は `uint64_t` です。m と表の予算は正でなければならず、0 なら `std::invalid_argument` です。
a と照会値は法 m で正規化します。指数0は `1 mod m` から始まります。

- `preperiod()` / `period()`：非周期部分の長さ T と、以後の最小周期 L。
- `occurrences(y)`：y が現れない場合は `std::nullopt`。
  現れる場合は最初の指数 `first` と周期 `period` を返します。
  `period=0` なら非周期部で一度だけ、正なら全出現指数は `first+k*period`（非負整数 k）です。
- m=1 の場合、T=0、L=1 で、全ての指数で剰余は0です。

```cpp
#include "daily/math/ModularPowerOrbit.hpp"
#include <cassert>

int main() {
    const eez::daily::ModularPowerOrbit orbit(2, 12); // 1, 2, 4, 8, 4, ...
    assert(orbit.preperiod() == 2 && orbit.period() == 2);
    const auto only = orbit.occurrences(2);
    assert(only && only->first == 1 && only->period == 0);
    const auto repeated = orbit.occurrences(8);
    assert(repeated && repeated->first == 3 && repeated->period == 2);
    assert(!orbit.occurrences(6));
}
```

## アルゴリズムと計算量

法を a と互いに素な部分 r と、それ以外の部分 d に分けます。
各段で残りの法と a の GCD を取り除くと、それまでに d 側の剰余が 0 に固定される指数 T が分かります。
T より前は元の法での冪をそのまま記録します。周期部では d 側が 0 であることを確かめ、
残る r 側の位数 L の範囲で baby-step giant-step を行います。

`B = min(ceil(sqrt(L)), max_babies)` とすると、構築は素因数分解・位数計算に加え
O(T + B log(B+1)) 時間、O(T+B) メモリです。1照会は O(T + ceil(L/B) log(B+1)) 回の探索・剰余演算で、
64ビットの GCD が1回加わります。予算を小さくするとメモリは減りますが、
巨大な周期での照会時間を抑える保証はありません。構築には `daily/math/Factor64.hpp` を使います。

検証：[Discrete Logarithm](https://judge.yosupo.jp/problem/discrete_logarithm_mod)（最初の出現指数）。
周期と全出現集合は別の総当たりテストで検証します。
