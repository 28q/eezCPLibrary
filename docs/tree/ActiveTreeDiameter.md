---
title: 有効な頂点集合の木上直径 (ActiveTreeDiameter)
documentation_of: ../../daily/tree/ActiveTreeDiameter.hpp
---

非負重み付きの固定された木が与えられる。各頂点の有効・無効を切り替えながら、有効頂点同士の最大距離や、指定頂点から最も遠い有効頂点を求める。

## 問題例

複数の観測地点が開閉する。二つの開いている地点の中で最も遠い組、または現在地から最も遠い開いている地点を答える。途中の無効頂点は通過してよい。

## API

- `ActiveTreeDiameter(n,edges,root=0)`: `TreeLengthEdge` で固定した無向木を構築する。辺長は非負で総和は符号付き 64 bit に収まること。初期状態では全頂点が無効。$N=0$ では辺を空、根を $0$ にする。非空木の頂点と根は $[0,N)$。
- `set_active(v,enabled=true)`: 頂点の状態を設定し、変化したかを返す。`active(v)` は状態の取得。どちらも範囲外の頂点は例外。
- `diameter()` は `u,v,distance`、`farthest(v)` は `vertex,distance`。有効頂点がなければ `nullopt`。ただし `farthest(v)` は先に頂点を検査するので、空の木には有効な照会点がない。有効頂点が一つなら、直径の両端は同じ頂点。
- 同距離の候補から一つを返す。距離は元の木のパスに沿って測り、途中の頂点の状態には依存しない。

## 計算量

構築 $O(N)$、更新 $O(\log^2 N)$、直径 $O(1)$、最遠点 $O(\log N)$、領域 $O(N)$。
$N$ は頂点数。辺長は変更しない。状態が変わらない更新、または有効頂点なしの有効な最遠点照会は $O(1)$。

ある頂点から集合内で最も遠い点の一つは、その集合の直径の両端のどちらか。区間ごとにその両端を持ち、二集合の結合では端点の組だけを調べる。

```cpp
#include "daily/tree/ActiveTreeDiameter.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
        const std::vector<TreeLengthEdge> edges{ {0,1,4}, {1,2,7}, {1,3,1} };
        ActiveTreeDiameter a(4,edges);
        a.set_active(0);
        a.set_active(2);
        assert(a.diameter()->distance == 11 && a.farthest(3)->vertex == 2);
        a.set_active(2,false);
        assert(a.diameter()->distance == 0);
}
```
