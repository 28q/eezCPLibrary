---
title: 辺追加に対応する橋・二辺連結成分 (IncrementalBridgeForest)
documentation_of: ../../daily/graph/IncrementalBridgeForest.hpp
---

無向グラフに辺を追加しながら、現在の橋と二辺連結成分を管理します。
二辺連結成分は、すべての橋を除いたグラフの連結成分です。
自己ループや平行辺を許し、同じ端点の辺も別の ID で扱います。

```cpp
#include "daily/graph/IncrementalBridgeForest.hpp"

int main() {
    eez::daily::IncrementalBridgeForest f(2);
    int a = f.add_edge(0, 1);
    if (!f.is_bridge(a)) return 1;
    int b = f.add_edge(0, 1);
    auto retired = f.last_retired();
    return f.is_bridge(a) || f.is_bridge(b)
        || retired.size() != 1 || retired[0] != a;
}
```

## API

`eez::daily::IncrementalBridgeForest(int n)` は頂点だけのグラフで初期化します。
頂点 ID と辺 ID は 0 始まりです。

- `int add_edge(u,v)`: 無向辺を追加して新しい辺 ID を返します。
- `bool is_bridge(id) const` / `int bridge_count() const`:
  現在その辺が橋かどうか / 橋の総数です。
- `last_retired() const`: 直近の追加により橋でなくなった既存の辺 ID を
  `std::span<const int>` で返します。順序は未規定です。
  同じ辺 ID は全履歴で 1 回しか現れません。次の成功した辺追加や
  オブジェクトの移動・破棄までに使用してください。
- `connected(u,v)` / `two_edge_connected(u,v)`:
  二頂点が同じ連結成分 / 二辺連結成分に属するかどうかです。
- `connected_component(v)` / `two_edge_component(v)`:
  現在の成分の代表頂点を返します。追加後に変わることがあります。

通常の連結成分と、二辺連結成分を別々のサイズ付き Union-Find で扱います。
異なる連結成分をつなぐ辺は橋になり、小さい側の森で根までの向きを反転します。
同じ連結成分をつなぐ辺は閉路を作り、その橋のパス上の二辺連結成分を併合します。

各頂点が小さい側の根変更に関与する回数は O(log(N+1)) です。
閉路の探索は消える橋の個数に比例し、各橋の消滅は 1 回です。
Union-Find の探索を O(log(N+1)+1) と数える保守的な上界では、
M 回の追加全体は O(N log²(N+1) + M log(N+1)) 時間、
領域は O(N+M) です。成分問い合わせ単体は O(log(N+1)+1)、
橋の判定と総数の取得は O(1) です。
再帰を使わず、C++20・SIMD 不要です。

背景: [Westbrook–Tarjan, Maintaining bridge-connected and biconnected components on-line](https://doi.org/10.1007/BF01758773)。
