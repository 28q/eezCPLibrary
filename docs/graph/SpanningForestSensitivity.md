---
title: 最小全域森の感度分析
documentation_of: ../../daily/graph/SpanningForestSensitivity.hpp
---

重み付き無向多重グラフに対し、元の連結成分それぞれを張る最小全域森を求める。
指定辺の採用・禁止・重み変更や、第2の異なる費用について、最小費用と初期森からの交換を求める。
非連結、負の重み、平行辺、自己ループを扱えます。

## API

- `SpanningForestSensitivity(n,edges)`：`Edge{u,v,weight}` 順に辺IDを付けます。
  重みは符号付き64ビット。初期解は重み・辺ID順の Kruskal 法で選びます。
- `cost()`、`forest()`：初期解の符号付き 128 ビット費用と入力辺 ID の `std::span<const int>`。ビューの寿命はインスタンスに従います。
- `forced(e)`、`forbidden(e)`：e を必須または禁止にしたときの最小解。
  元の連結成分を張れなければ `nullopt`。元の橋を禁止して成分を分割する解は許さず、自己ループを必須にはできない。
- `reweighted(e,w)`：e だけを独立に w へ変更した場合の最小解。
  グラフを更新せず、各照会が初期入力から独立する。自己ループの重みだけを変えても解は変わらない。
- `strict_second()`：初期値より真に大きな費用の最小解。存在しなければ `nullopt`。同じ費用の別の森は第 2 解に数えません。
- 各解の `Change{cost,add,remove}` は初期解との辺交換を表し、
  add を加え、remove を除けば該当する森になる。両 ID が `-1` なら辺集合は初期解と同じ。
  重み変更の場合は、辺集合が同じでも費用が変わり得る。範囲外の辺 ID は全ての辺照会で `std::out_of_range`。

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
