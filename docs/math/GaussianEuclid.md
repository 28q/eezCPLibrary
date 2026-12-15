---
title: ガウス整数の除算・最大公約数・Bézout 係数
documentation_of: //daily/math/GaussianEuclid.hpp
---

ガウス整数 a+bi（a,b は整数）に対する、厳密な Euclid の互除法です。浮動小数点は使いません。

## API

`eez::daily` 名前空間にあります。`GaussianInteger{real, imag}` の成分は `int64_t` です。

- `gaussian_divmod(a,b)`：`a=q*b+r` となる商 q と余り r を返します。
  a/b の実部・虚部をそれぞれ最も近い整数に丸め、ちょうど半分なら0に近い側を選びます。
  r のノルムは b のノルムの半分以下です。b=0 は `std::domain_error` です。
- `gaussian_gcd(a,b)`：最大公約数を返します。非零なら、単元倍のうち実部が正、虚部が非負となるものを選びます。
  a=b=0 なら0です。
- `gaussian_extended_gcd(a,b)`：同じ規約の `gcd` と、
  元の入力順で `a*u+b*v=gcd` を満たす係数 `u,v` を返します。

入力各成分の絶対値は 2の61乗以下です。範囲を超える場合は `std::out_of_range` です。
戻り値は符号付き64ビットで、中間計算に GCC / Clang の符号付き128ビット整数拡張を使います。
Bézout 係数は入力制限より大きい場合があります。

```cpp
#include "daily/math/GaussianEuclid.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const auto [q, r] = gaussian_divmod({7, 1}, {3, 0});
    assert((q == GaussianInteger{2, 0} && r == GaussianInteger{1, 1}));
    assert((gaussian_gcd({4, 2}, {2, 0}) == GaussianInteger{2, 0}));
}
```

## 計算量と値の範囲

各段で余りのノルムが半分以下となるので、最大入力成分の絶対値を A とすると
O(log(A+1)) 時間・O(1) 空間です。係数が不要なら通常の gcd だけを計算できます。

拡張版は初めにノルムの大きい方を前にします。以後の余りを r_k、
その係数を u_k、v_k とすると、隣接段の係数行列の行列式は単元です。
したがって `|u_(k+1) r_k| <= |b| + |u_k r_(k+1)|` が成り立ち、v 側も a を使った同じ式です。
2段で余りの絶対値が半分以下になるので、初回の係数も含め
`|u_(k+1) r_k| <= 2|b|`、`|v_(k+1) r_k| <= 2|a|` が従います。
非ゼロのガウス整数の絶対値は1以上なので、係数は符号付き64ビットに収まります。
最後に最大公約数と係数の両方に同じ単元を掛けます。

検証：[Gcd of Gaussian Integers](https://judge.yosupo.jp/problem/gcd_of_gaussian_integers)。
