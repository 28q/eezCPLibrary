---
title: 合成数を含む法での平方根
documentation_of: ../../daily/math/ModularSquareRoots.hpp
---

非負整数 $a$ と正の法 $m$ に対して、二次合同式 $x^2\equiv a\pmod m$ を満たす最小非負剰余の集合を求める。
$a,m$ は `uint64_t`。$a$ は法で還元する。全解は周期ブロックに分けて保持する。

## API

`eez::daily` 名前空間にあります。

- `modular_sqrt_prime(a, p)`：素数 $p$ を法とする平方根を1つ返す。最小の非負根とは限らない。
  解なしは `std::nullopt`。p が素数でない場合は `std::invalid_argument` です。
- `modular_square_roots(a, m)`：全ての根を `ModularSquareRoots` として返します。
  `m=0` は `std::invalid_argument`、`m=1` の唯一の根は 0 です。
- 結果の `modulus()`、`stride()`、`residues()`：法 $m$、共通間隔 $S$、先頭ブロック $[0,S)$ にある昇順の根の列。$S$ は $m$ を割り切る。解がなければ $S=1$ で根の列は空。
  すべての根は `k*S+r`（`0 <= k < m/S`、r は剰余列の要素）です。
  剰余列は読み取り専用の span で、結果オブジェクトが生存している間だけ使えます。
- `count()`：全ブロックの根の総数。先頭ブロックに $R$ 個あれば $R\cdot(m/S)$。
  `kth(k)`：全解を昇順に並べた0始まりの第 $k$ 根。範囲外は `nullopt`。構築後は両方 $O(1)$。

```cpp
#include "daily/math/ModularSquareRoots.hpp"
#include <cassert>

int main() {
    const auto roots = eez::daily::modular_square_roots(4, 32);
    assert(roots.count() == 8 && roots.stride() == 16);
    assert(roots.kth(0) == 2 && roots.kth(7) == 30);
    assert(!eez::daily::modular_square_roots(3, 8).kth(0));
}
```

## アルゴリズム

素数の場合は Tonelli–Shanks 法を使います。合成数は `daily/math/Factor64.hpp` で素因数分解します。
各素数冪について、a が0なら必要な素数冪の倍数だけを残します。
そうでなければ、素因数の指数が奇数なら解なし、偶数ならその分を割って単元の根を持ち上げます。
奇素数では根を1桁ずつ補正し、2冪では各根から高々2候補を試します。
最後に素数冪全体ではなく、各局所解の間隔を法とした中国剰余定理で結合します。

全解を展開せず、保持領域は先頭ブロックの根数 $R$ に比例する。
構築中は CRT の各段で中間剰余を生成するため、ピーク領域は途中の最大剰余数にも依存する。最後の整列は $R\ge2$ で $O(R\log R)$。
探索時間は素因数分解や Tonelli–Shanks 法の非剰余探索にも依存する。モジュラ乗算に GNU 拡張の128ビット整数型を使う。

参考：[FLINT の Tonelli–Shanks 法の解説](https://flintlib.org/doc/algorithms/number-theory/sqrt-mod-p.html)。
検証：[Sqrt Mod](https://judge.yosupo.jp/problem/sqrt_mod)（素数専用 API）。合成数の全根は別の総当たりテストで検証します。
