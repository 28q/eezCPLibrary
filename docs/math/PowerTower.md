---
title: 冪塔の剰余と上限付き評価
documentation_of: ../../daily/math/PowerTower.hpp
---

非負整数の底の列に対して、右結合の冪塔の剰余、または指定上限で打ち切った値を、巨大整数を作らずに求める。
底が異なる列や、同じ底を巨大な高さまで繰り返すテトレーションに対応します。
空の冪塔は 1、`0^0` は 1 と定義します。

## API

`eez::daily` 名前空間にあります。底・法・高さ・上限・数値の戻り値は `uint64_t`。区間の添字だけは `size_t`。

- `PowerTowerModulus(m)`：法 m のオイラーの φ 関数を 1 まで繰り返した列を構築します。
  m=0 は `std::invalid_argument`。同じ法の照会に使い回せます。
  `modulus()` は元の法、`totient_chain()` は元の法から始まり、1で終わる読み取り専用の `span`。法1なら列は `{1}`。span の有効範囲は元のオブジェクトの保持領域に従う。
- `PowerTowerIndex(bases)`：底の `std::span<const uint64_t>` をコピーします。
  `mod(l,r,plan)` は半開区間 `[l,r)` の法ごとの剰余、
  `capped(l,r,cap)` は同区間の値と cap の小さい方を返します。
  添字は0始まり。区間が不正なら `out_of_range`。`mod` は正の法の最小非負剰余で、法1なら常に0。`capped` は上限0なら常に0、上限1なら冪塔が0か正かを返す。
- `tetration_mod(base,height,plan)` / `tetration_capped(base,height,cap)`：
  同じ底を `height` 個並べた冪塔を評価する。高さ0は空の冪塔。底が0なら偶数の高さで1、奇数の高さで0（指定された法または上限を適用する前の値）。底の列は作らない。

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

底の列の前処理は長さ $N>0$ で時間・領域 $O(N)$。$N=0$ は定数。
法 $m\ge2$ の前処理では、長さ $O(\log m)$ の $\varphi$ の列を保持する（$m=1$ なら1要素）。各法の素因数分解を `daily/math/Factor64.hpp` で行う。
この前処理後の剰余評価は $m\ge2$ で $O(\log^2 m)$ ワード演算。上限 $C\ge2$ の打ち切り評価は $O(\log C)$ ワード演算。法1・上限0/1の照会は定数時間。
上限付き評価では底ごとに必要な最小の指数へ上限を縮め、底が0のときは先頭の連続 0 の偶奇だけを見ます。
高さに比例する再帰はありません。積と持ち上げた指数には GCC / Clang の128ビット整数拡張を使います。

検証：[Tetration Mod](https://judge.yosupo.jp/problem/tetration_mod)（同じ底の剰余）。
異なる底と上限付き評価は独立した整数オラクルで検証します。
