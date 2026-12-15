---
title: 冪塔の剰余と上限付き評価
documentation_of: //daily/math/PowerTower.hpp
---

右結合の冪塔 `a[l]^(a[l+1]^(…))` を、値そのものを巨大整数で作らずに評価します。
底が異なる列や、同じ底を巨大な高さまで繰り返すテトレーションに対応します。
空の冪塔は 1、`0^0` は 1 と定義します。

## API

`eez::daily` 名前空間にあります。底・法・高さ・上限・戻り値は `uint64_t` です。

- `PowerTowerModulus(m)`：法 m のオイラーの φ 関数を 1 まで繰り返した列を構築します。
  m=0 は `std::invalid_argument`。同じ法の照会に使い回せます。
  `modulus()` は元の法、`totient_chain()` は φ の列を表す読み取り専用 span です。
- `PowerTowerIndex(bases)`：底の `std::span<const uint64_t>` をコピーします。
  `mod(l,r,plan)` は半開区間 `[l,r)` の法ごとの剰余、
  `capped(l,r,cap)` は同区間の値と cap の小さい方を返します。
  区間の指定が不正なら `std::out_of_range` です。cap=0 の答えは常に0です。
- `tetration_mod(base,height,plan)` / `tetration_capped(base,height,cap)`：
  同じ底を height 個並べた冪塔を評価します。底の列を作る必要はありません。

```cpp
#include "daily/math/PowerTower.hpp"
#include <cassert>
#include <cstdint>

int main() {
    using namespace eez::daily;
    const std::uint64_t a[]{2, 3, 2, 0, 0};
    const PowerTowerIndex index(a);
    const PowerTowerModulus plan(100);
    assert(index.mod(0, 3, plan) == 12); // 2^(3^2) = 512
    assert(index.capped(0, 3, 255) == 255);
    assert(index.mod(3, 5, plan) == 1); // 0^0
    assert(tetration_mod(2, 3, plan) == 16);
}
```

## アルゴリズムと計算量

法 m の指数は φ(m) を法として再帰的に求めます。
元の指数が φ(m) 以上かは上限付き評価で確かめ、その場合だけ剰余に φ(m) を足します。
m の各素数冪について、底がその素数と互いに素なら通常の Euler の定理が適用できます。
そうでなければ、φ(m) 以上の指数は素数冪の指数以上なので、元の冪と持ち上げた冪はともに0です。
法をまたいで正しいことは中国剰余定理から従います。

底の列の前処理は O(n) 時間・メモリです。φ の列の構築は
`daily/math/Factor64.hpp` による各法の素因数分解を含みます。
準備後の剰余評価は O(log²(m+1)) ワード演算、上限付き評価は O(log(cap+2)) ワード演算です。
上限付き評価では底ごとに必要な最小の指数へ上限を縮め、底が0のときは先頭の連続 0 の偶奇だけを見ます。
高さに比例する再帰はありません。積と持ち上げた指数には GCC / Clang の128ビット整数拡張を使います。

検証：[Tetration Mod](https://judge.yosupo.jp/problem/tetration_mod)（同じ底の剰余）。
異なる底と上限付き評価は独立した整数オラクルで検証します。
