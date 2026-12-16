---
title: 素数法の k 乗根集合
documentation_of: ../../daily/math/PrimeKthRootCosets.hpp
---

`daily/math/PrimeKthRootCosets.hpp` は、素数 p に対し
`x^k = a (mod p)` の全解を、列挙せずに表します。入力と出力は符号なし64ビットです。

## API

- `PrimeKthRootCosets(p)`：法 p を固定します。素数でなければ `invalid_argument`。
  p−1 の素因数分解と原始根の探索を行います。`modulus()` は p を返します。
- `roots(k,a)`：a を p で正規化し、解なしなら `nullopt`。
  解があれば `Coset` から `representative()`、`step()`、`count()` を取得できます。
  `at(i)` は0始まりの i 番目の解（範囲外なら `nullopt`）です。
  通常は `representative() * step()^i mod p` の順で、値の昇順ではありません。
- `0^0=1` とします。k=0 かつ a=1 の全剰余解なら
  `all_residues()` が真で、`at(i)=i` です。この場合に乗法ステップは使いません。
  k>0 かつ a=0 では0だけが解です。

p−1 の互いに素な素数冪ごとに解を求めて合成します。
指数 k と互いに素な成分はべき乗だけで解けます。そうでない成分で
`1 < gcd(k,ℓ^e) < ℓ^e` のときだけ Pohlig–Hellman 法で ℓ 進の桁を求めます。
1桁あたり O(√ℓ log ℓ+log p) 回の演算、作業領域 O(√ℓ) です。
混合する成分は ℓ²≤p−1 なので、各桁で共有する探索表は高々65,536件です。
その他の成分はそれぞれ O(log p)、`at(i)` は O(log i) 回の演算です。
前処理時間は `Factor64` の素因数分解と、原始根の探索で試した候補数にも依存します。
解の個数に比例する割り当てはありません。

```cpp
#include <cassert>
#include "daily/math/PrimeKthRootCosets.hpp"

int main() {
    const eez::daily::PrimeKthRootCosets plan(13);
    const auto roots = plan.roots(2,4);
    assert(roots && roots->count() == 2);
    const auto x = *roots->at(1);
    assert(x*x % 13 == 4);
}
```

Library Checker の [Kth Root (Mod)](https://judge.yosupo.jp/problem/kth_root_mod) は
解の有無と代表元を検証します。解集合全体は別の全列挙テストでも比較しています。
