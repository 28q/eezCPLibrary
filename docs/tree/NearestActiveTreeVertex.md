---
title: 森上の最寄り有効頂点
documentation_of: ../../daily/tree/NearestActiveTreeVertex.hpp
---

無向・辺重みなしの森と頂点の有効化・無効化に対し、指定頂点に最も近い有効頂点とその距離を求める。

初期状態では全頂点が無効。距離は辺数。距離が同じなら頂点番号の小さい方を返す。他の木の頂点は候補に含めない。

## API

`NearestActiveTreeVertex(n, edges)` に無向辺を渡す。
- `set_active(v, value)`: 有効状態を設定し、状態が変化したとき真。
- `active(v)`: 有効状態を返す。
- `nearest(v)`: `{vertex,distance}` の `optional`。同じ木に有効頂点がなければ `nullopt`。

## 計算量

構築時間と最大領域 $O(N\log(N+2))$、更新 $O(\log^2(N+2))$、照会 $O(\log(N+2))$。重心分解の祖先ごとに、有効頂点への距離の最小値を保つ。

```cpp
#include "daily/tree/NearestActiveTreeVertex.hpp"
int main() {
    std::vector<std::pair<int,int>> e={ {0,1},{1,2} };
    eez::daily::NearestActiveTreeVertex x(3,e);
    x.set_active(0); x.set_active(2);
    auto p=x.nearest(1);
    return !(p && p->vertex==0 && p->distance==1);
}
```
