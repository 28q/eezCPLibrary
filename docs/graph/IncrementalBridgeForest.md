---
title: 辺追加に対応する橋・二辺連結成分 (IncrementalBridgeForest)
documentation_of: ../../daily/graph/IncrementalBridgeForest.hpp
---

無向グラフへの辺の追加に対して、現在の橋と二辺連結成分を求める。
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
頂点 ID と辺 ID は $0$ 始まり。負の頂点数は `std::invalid_argument`、範囲外の頂点・辺 ID は `std::out_of_range`。追加できる辺は高々 `INT_MAX` 本で、それを超える追加は `std::length_error`。

- `int add_edge(u,v)`：無向辺を追加し、入力順の新しい辺 ID を返します。
  自己ループや、すでに同じ二辺連結成分に属する頂点同士をつなぐ辺にも ID を発行します。削除は扱いません。
- `bool is_bridge(id) const` / `int bridge_count() const`:
  現在その辺が橋かどうか / 橋の総数です。
- `last_retired() const`: 直近の追加により橋でなくなった既存の辺 ID を
  `std::span<const int>` で返します。順序は未規定です。
  同じ辺 ID は全履歴で 1 回しか現れません。追加前は空。次の辺追加、またはオブジェクトへの代入・移動・破棄より前に使い、必要ならコピーします。
- `connected(u,v)` / `two_edge_connected(u,v)`:
  二頂点が同じ連結成分 / 二辺連結成分に属するかどうかです。
- `connected_component(v)` / `two_edge_component(v)`:
  現在の成分の代表頂点を返します。追加後に変わることがあります。

## 仕組みと計算量

通常の連結成分と二辺連結成分を、別々のサイズ付き Union-Find で扱います。
異なる連結成分をつなぐ辺は橋になり、小さい側の森で根までの向きを反転します。
同じ連結成分をつなぐ辺は閉路を作り、その橋のパス上の二辺連結成分を併合します。

各頂点が小さい側の根変更に関与する回数は $O(\log N)$ です。
閉路の探索は両端から交互に登り、消える橋の個数に比例する回数だけ森のリンクをたどる。各橋の消滅は高々 1 回。
Union-Find の探索を $O(\log N)$ と数える保守的な上界では、
初期化は $O(N)$。$N\ge2$ で $M$ 回の追加全体は時間 $O(N\log^2 N+M\log N)$、領域 $O(N+M)$。
成分の照会単体は $O(\log N)$、橋の判定と総数の取得は $O(1)$。頂点が $1$ 個なら、各追加・照会は定数時間。
再帰を使わず、C++20・SIMD 不要です。

背景: [Westbrook–Tarjan, Maintaining bridge-connected and biconnected components on-line](https://doi.org/10.1007/BF01758773)。
