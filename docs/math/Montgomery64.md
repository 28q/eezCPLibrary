---
title: 64 ビット奇数法の Montgomery 算術
documentation_of: ../../daily/math/Montgomery64.hpp
---

## 問題

実行時に与えられる正の奇数 \\(m\\) に対して、加減乗算・べき乗・逆元を繰り返し求める。
\\(m\\) は uint64_t 全域の奇数を許し、128 ビット拡張整数型や AVX を使わない。

## API

- `Montgomery64(m)`: 正の奇数の法で構築する。ゼロまたは偶数なら `std::invalid_argument`。`modulus()` は構築時の法を返す。
- `encode(x)` / `encode_signed(x)` / `decode(r)`: 通常の残余値と Montgomery 表現を相互変換する。
  `encode` は `uint64_t`、`encode_signed` は `int64_t` の全範囲の値を正規化する。
  `decode` の値は $[0,m)$。デフォルト構築した `Residue` はゼロで、`one()` は乗法単位元。
- `add(a,b)` / `subtract(a,b)` / `multiply(a,b)` / `power(a,k)`:
  変換済み表現のまま演算する。`k` は `uint64_t`。指数0では底によらず `one()`。結果の数値を使うときは `decode`。
- `inverse(a)`: 逆元が存在しなければ std::nullopt。素数法である必要はない。
  \\(m=1\\) では唯一の剰余 0 を単位元とし、逆元も 0 を返す。

同じ数値の法に対して構築した Residue だけを一緒に使うこと。
異なる法からの混在を検査するタグは保存しない。`Residue` の `==` も法を比較しない。
小さい値の一度だけの乗算では、通常の剰余演算のほうが短い場合がある。

## 計算量

ワード幅を \\(W=64\\) として、前計算 \\(O(W)\\)、加減乗算と相互変換は \\(O(1)\\) ワード演算、
べき乗は $$k\ge2$$ で $$O(\log k)$$、逆元は拡張 Euclid 法で $$m\ge2$$ なら $$O(\log m)$$。それぞれ $$k\le1$$、$$m=1$$ なら定数時間。
追加空間は \\(O(1)\\)。
乗算は \\(R=2^{64}\\) による Montgomery 還元で、\\(m\\) が大きいときの 65 ビット商も
桁上がりを明示的に扱うことで範囲内に戻す。

## 使用例

~~~cpp
#include "daily/math/Montgomery64.hpp"
#include <cassert>
int main() {
    constexpr eez::daily::Montgomery64 ctx(21);
    constexpr auto a=ctx.encode(5);
    constexpr auto b=ctx.encode_signed(-4);
    static_assert(ctx.decode(ctx.multiply(a,b))==1);
    assert(ctx.inverse(a)==b);
}
~~~
