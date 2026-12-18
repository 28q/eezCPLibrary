---
title: 合成数法を含む二項係数
documentation_of: ../../daily/math/CompositeBinomial.hpp
---

非負整数 $n,k$ と正の法 $m$ に対して、二項係数 $\binom nk$ を $m$ で割った剰余を求める。
法が素数でなくても同じ法で複数回照会できる。法と照会引数は `uint64_t`。GNU拡張の128ビット整数型を使う。

## API

- `eez::daily::CompositeBinomial(modulus, table_budget = 1'000'000, fallback_limit = 100'000)`：
  法の素因数分解を行い、素因数の昇順に表を準備します。
  法が0なら `invalid_argument`。
  各素数冪 q は予算から q 枠を使い、枠ごとに64ビット値を2個（計16バイト）保持します。
  残予算に収まらない素数冪は表を作らず、他の素数冪の評価は妨げません。
- `modulus()`：設定した法。
- `choose(n,k)`：二項係数を法で割った剰余。法が1、または `k>n` なら0。
  表のない素数冪ごとに、$K=\min(k,n-k)$ 項の積と単元の逆元1回で求める。
  その素数冪で剰余が0と分かる場合を除き、項数が `fallback_limit` を超えると
  `length_error` になります。大きな法と大きな k の全組合せを対象とした実装ではありません。

## 計算量

前計算では法の素因数分解に加え、各素数冪 $q$ に $O(\log q)$ 回の剰余演算と、実際に確保した表の枠数に比例する時間・領域を使う。各素数冪の管理情報は定数領域。

照会は素数冪 $q=p^e$ ごとに以下の時間を使い、中国剰余定理で合成する。

- 表あり、または $q$ での剰余が0：$O(1+\log_p(n+1))$。
- 表なしで剰余が非零：$O((K+1)(1+\log_p(n+1))+\log q)$。末尾の項は分母の単元部分を累乗で1回反転する費用。
- $k=0$・$k>n$・$m=1$ は素数冪を処理せず、定数時間。

```cpp
#include <cassert>
#include "daily/math/CompositeBinomial.hpp"

int main() {
    const eez::daily::CompositeBinomial plan(72);
    assert(plan.choose(10, 3) == 48);
    assert(plan.choose(4, 8) == 0);
}
```
