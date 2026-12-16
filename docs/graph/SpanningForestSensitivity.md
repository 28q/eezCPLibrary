---
title: 最小全域森の感度分析
documentation_of: ../../daily/graph/SpanningForestSensitivity.hpp
---

各連結成分を張る最小全域森と、辺1本だけを変更する場合の最適値を求めます。
非連結、負の重み、平行辺、自己ループを扱えます。

## API

- `SpanningForestSensitivity(n,edges)`：`Edge{u,v,weight}` 順に辺IDを付けます。
  重みは符号付き64ビット。初期解は重み・辺ID順の Kruskal 法で選びます。
- `cost()`、`forest()`：初期解の符号付き128ビット費用と辺IDのビュー。
- `forced(e)`、`forbidden(e)`：e を必須または禁止にしたときの最小解。
  元の連結成分を張れなければ `nullopt`。自己ループを必須にはできません。
- `reweighted(e,w)`：e だけを独立に w へ変更した場合の最小解。
  連続更新ではありません。
- `strict_second()`：初期値より真に大きな費用の最小解。存在しなければ `nullopt`。
- 各解の `Change{cost,add,remove}` は初期解との辺交換を表し、
  両IDが −1 なら交換不要です。

非採用辺を挿入するとき、木上の経路から最大重みの辺を1本外します。
採用辺を除く場合は、そのカットを横切る最安の非採用辺で補います。
真に大きい第2解には、経路上の挿入辺より軽い最大の重みを使います。
全域森の基底交換では、任意の代替解との費用差を非負の一辺交換差の和で表せるため、
正の交換差の最小値が第2解の差になります。

構築は O(n+m log m+m log² n)、領域は O(n+m)。
各辺に対する問い合わせは O(1) です。

```cpp
#include <cassert>
#include "daily/graph/SpanningForestSensitivity.hpp"
int main() {
    using F=eez::daily::SpanningForestSensitivity;
    const F::Edge es[] = { {0,1,1}, {1,2,1}, {0,2,3} };
    const F index(3,es);
    assert(index.cost()==2 && index.forced(2)->cost==4 && index.strict_second()->cost==4);
}
```
