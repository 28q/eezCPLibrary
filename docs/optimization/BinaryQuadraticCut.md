---
title: 0/1 二次目的関数の最小カットと下界
documentation_of: ../../daily/optimization/BinaryQuadraticCut.hpp
---

## 問題

0/1 変数の選択費用とペアの同時選択費用が与えられる。二次目的関数の最小値、またはその下界と固定できる変数を求める。

## API

- `BinaryQuadraticCut(unary,terms,constant=0)`：目的関数は
  定数 + Σaᵢxᵢ + Σbᵢⱼxᵢxⱼ。入力は符号付き64ビット。
  組は `Term{u,v,coefficient}`、変数番号は 0-indexed で範囲外は `std::out_of_range`。順序違いの組や重複をまとめ、自己対は一次項に加える。
- `vertex_count()`、`source()`、`sink()`、`arcs()` を使って最大流を解きます。
  容量と定数差 `offset()` は符号付き128ビットです。容量自体は非負です。
  `lifted()` が偽なら $n+2$ 頂点（まとめた二次係数がすべて非正）、真なら $2n+2$ 頂点。
- `decode(side,flow)`：各頂点の始点側を1、終点側を0とするマスクと、
  `arcs()` 順の流量を渡します。流量保存則とカット値との一致を確認し、
  不正な証明は `std::invalid_argument`。流量は各容量の範囲内で、カットの始点は1、終点は0でなければならない。
- 結果は `twice_lower_bound`（厳密な下界の2倍）と `labels`。
  `labels` の $-1$ は未確定、$0,1$ は固定できる値。下界は `twice_lower_bound` を2で割った有理数で、奇数なら半整数。任意の割当のうち確定したビットを上書きしても
  元の目的関数は悪化しません。全ビットを復元できたときは `exact_value` も返ります。
  一般の二次目的関数を厳密に最小化する機能ではありません。

辺の項が $m\ge2$ 個なら構築 $O(n+m\log m)$ 時間。$m\le1$ なら構築は頂点数に比例する。証明検査・領域は $O(n+m)$。
最大流の計算量は呼び出し側の解法に依存します。

```cpp
#include <cassert>
#include "daily/optimization/BinaryQuadraticCut.hpp"
int main() {
    using Q=eez::daily::BinaryQuadraticCut;
    const std::int64_t costs[] = {1,2};
    const Q graph(costs, {});
    const std::uint8_t side[] = {0,0,1,0};
    const Q::Wide flow[] = {0,0};
    assert(graph.decode(side,flow).exact_value==0);
}
```

参考: [Kolmogorov, Generalized roof duality and bisubmodular functions](https://arxiv.org/abs/1005.2305)。
