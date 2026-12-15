---
title: 全ての根に対する有向全域木の重み和
documentation_of: ../../daily/graph/arborescence_weights.hpp
---

各頂点を根としたときの、**根に向かう**有向全域木の重み和を一括で求める。
根以外の各頂点から辺を 1 本ずつ選び、どこから出発しても根に着くようにする。
木の重みは選んだ辺の重みの積。全ての辺の重みを 1 にすれば本数を数えられる。

## API

```cpp
#include "daily/graph/arborescence_weights.hpp"
using eez::daily::arborescence_weights;
```

- `arborescence_weights(n, edges)` は長さ `n` の `std::vector<F>` を返す。
  要素 `r` が根 `r` に対する答え。根から外へ向かう木は全辺を反転して渡す。
- `n` は `int`。辺列は `std::vector<std::tuple<int, int, F>>`。
  `(u, v, w)` は重み `w` の辺 `u → v`。自己ループは無視し、多重辺は別々に数える。
- 空グラフでは `{}`、1 頂点では空積により `{1}`。
  `n < 0` または端点が `[0, n)` の外なら `std::invalid_argument` を投げる。
- `F` は素数を法とする modint など、零判定が正確な体を使う。
  `F(0)`, `F(1)`, `==`, `-`, `*`, `+=`, `-=`, `*=`, 非零元の `.inv()` が必要。
  重みの相殺があるため、答え 0 は必ずしも木が存在しないことを意味しない。

### 使用例

```cpp
#include "daily/graph/arborescence_weights.hpp"
#include "daily/convolution/ntt998.hpp"

int main() {
    using F = eez::daily::ntt998::mint;
    std::vector<std::tuple<int, int, F>> edges{
        {0, 1, 2}, {0, 1, 3}, {1, 0, 7}
    };
    auto t = eez::daily::arborescence_weights(2, edges);
    // 根 0 には 1 → 0 のみ。根 1 には 0 → 1 の 2 通り。
    return t[0] == F(7) && t[1] == F(5) ? 0 : 1;
}
```

### 原理と計算量

各辺 $u \to v$ の重みを $L_{uu}$ に足し、$L_{uv}$ から引いて
出次数ラプラシアン $L$ を作る。有向行列木定理より、
根 $r$ の答えは $L$ の第 $r$ 行・第 $r$ 列を除いた行列式である。

$L^\top$ の列和は 0 なので、同じ列の余因子は全て等しい。
したがって $L^\top$ の最終行を除き、
`signed_maximal_minors` を 1 回呼ぶだけで全ての主余因子が得られる。
特定の根の答えで割らないため、その値が 0 でもよい。

辺数を $E$ として、体の演算は $O(n^3+E)$ 回、逆元は高々 $n-1$ 回
（$n \ge 1$）。入力を除く空間は $O(n^2)$。疎グラフでも密行列を作る。
