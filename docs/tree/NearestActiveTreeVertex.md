---
title: 森上の最寄り有効頂点
documentation_of: ../../daily/tree/NearestActiveTreeVertex.hpp
---

無向・辺重みなしの森と頂点の有効化・無効化に対し、指定頂点に最も近い有効頂点とその距離を求める。

初期状態では全頂点が無効。距離は辺数で、同距離なら頂点番号の小さい方を返します。
他の木の頂点は候補に含めず、照会点そのものが有効なら距離 $0$ で返ります。

## API

`NearestActiveTreeVertex(n, edges)` に無向森の辺を渡す。自己ループ・平行辺・閉路は `std::invalid_argument`、範囲外の辺端点は `std::out_of_range`。空の森は構築できるが、頂点照会はできない。
- `set_active(v, value=true)`：状態を指定値に設定する（反転ではありません）。前と同じ状態なら何もせず偽、変化したら真。
- `active(v)`: 有効状態を返す。
- `nearest(v)`: `{vertex,distance}` の `optional`。同じ木に有効頂点がなければ `nullopt`。各 API の頂点番号は $0$ 始まりで、範囲外は `std::out_of_range`。

## 計算量

構築時間と最大領域 $O(N\log N)$、更新 $O(\log^2 N)$、照会 $O(\log N)$。状態が変わらない `set_active` と `active` は $O(1)$。重心分解の祖先ごとに、有効頂点への距離の最小値を保つ。

頂点数 $1$ 以下では、構築と有効な各操作の時間・領域は定数。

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
