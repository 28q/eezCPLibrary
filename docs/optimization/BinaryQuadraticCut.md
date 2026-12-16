---
title: 0/1 二次目的関数の最小カットと下界
documentation_of: ../../daily/optimization/BinaryQuadraticCut.hpp
---

# 0/1 二次目的関数の最小カットと下界

変数を選ぶ費用と、2つを同時に選ぶ費用を最小化します。
同時選択が割引だけなら最小カットで厳密に解けます。
加算ペナルティも含むときは、下界と安全に固定できる変数を求めます。

## API

- `BinaryQuadraticCut(unary,terms,constant=0)`：目的関数は
  定数 + Σaᵢxᵢ + Σbᵢⱼxᵢxⱼ。入力は符号付き64ビット。
  順序違いの組や重複をまとめ、自己対は一次項に加えます。
- `vertex_count()`、`source()`、`sink()`、`arcs()` を使って最大流を解きます。
  容量と定数差 `offset()` は符号付き128ビットです。容量自体は非負です。
  `lifted()` が偽なら n+2 頂点、真なら 2n+2 頂点です。
- `decode(side,flow)`：各頂点の始点側を1、終点側を0とするマスクと、
  `arcs()` 順の流量を渡します。流量保存則とカット値との一致を確認し、
  不正な証明は例外になります。
- 結果は `twice_lower_bound`（厳密な下界の2倍）と `labels`。
  −1 は未確定です。任意の割当のうち確定したビットを上書きしても
  元の目的関数は悪化しません。全ビットを復元できたときは `exact_value` も返ります。
  一般の二次目的関数を厳密に最小化する機能ではありません。

構築時間 O(n+m log(m+1))、証明検査 O(n+m)、領域 O(n+m)。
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
