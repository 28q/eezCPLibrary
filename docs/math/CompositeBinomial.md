---
title: 合成数法を含む二項係数
documentation_of: ../../daily/math/CompositeBinomial.hpp
---

`daily/math/CompositeBinomial.hpp` は、同じ法で複数の二項係数を計算します。
法・引数は符号なし64ビット。素数だけでなく、素数冪を含む合成数法にも対応します。

## API

- `CompositeBinomial(modulus, table_budget = 1'000'000, fallback_limit = 100'000)`：
  法の素因数分解を行い、素因数の昇順に表を準備します。
  法が0なら `invalid_argument`。
  各素数冪 q は予算から q 枠を使い、枠ごとに64ビット値を2個（計16バイト）保持します。
  残予算に収まらない素数冪は表を作らず、他の素数冪の評価は妨げません。
- `modulus()`：設定した法。
- `choose(n,k)`：二項係数を法で割った剰余。法が1、または `k>n` なら0。
  表のない素数冪は、対称性を用いて最大 `min(k,n-k)` 項の積で計算します。
  その素数冪で剰余が0と分かる場合を除き、項数が `fallback_limit` を超えると
  `length_error` になります。大きな法と大きな k の全組合せを対象とした実装ではありません。

表構築は素因数分解の時間に加え、準備した表の枠数に比例します。
各素数冪で階乗の付値と単元部分を別々に求め、中国剰余定理で合成します。
表を使用する評価は素数 p に対して O(1+log_p n) 回の演算です。
表なしの場合は、これに加え積の計算と O(log q) 回の単元の逆元計算が必要です。
各項からの素因子の除去にかかる時間も含めた安全な上界は
O((min(k,n-k)+1)(1+log_p n)+log q) です。

```cpp
#include <cassert>
#include "daily/math/CompositeBinomial.hpp"

int main() {
    const eez::daily::CompositeBinomial plan(72);
    assert(plan.choose(10, 3) == 48);
    assert(plan.choose(4, 8) == 0);
}
```
