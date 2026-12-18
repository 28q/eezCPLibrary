---
title: 冪剰余の出現指数・周期
documentation_of: ../../daily/math/ModularPowerOrbit.hpp
---

## 問題

底 $a$、法 $m$、照会する剰余に対して、$a^e\bmod m$ と一致する非負指数 $e$ を求める。
$a$ と $m$ は互いに素でなくてよい。

## API

`eez::daily::ModularPowerOrbit(a, m, max_babies=1'000'000)` で構築します。
整数引数は `uint64_t` です。m と表の予算は正でなければならず、0 なら `std::invalid_argument` です。
底と照会値は法 $m$ で正規化します。指数0は $1\bmod m$（底が0の場合も同じ）。
実装にはコンパイラの `__uint128_t` が必要です。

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
時間 $O(T+B\log(B+1))$、領域 $O(T+B)$ です。1照会では最大 $\lceil L/B\rceil$ 回の二分探索と剰余更新を行い、
時間 $O(T+\lceil L/B\rceil\log(B+1))$ に必要時の64ビットGCDが加わります。$B=1$ でも探索時間がかかります。予算を小さくするとメモリは減りますが、
巨大な周期での照会時間を抑える保証はありません。構築には `daily/math/Factor64.hpp` を使います。

検証：[Discrete Logarithm](https://judge.yosupo.jp/problem/discrete_logarithm_mod)（最初の出現指数）。
周期と全出現集合は別の総当たりテストで検証します。
