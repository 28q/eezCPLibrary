---
title: 木の直径・各頂点の最遠距離
documentation_of: ../../daily/tree/TreeDiameter.hpp
---

非負の辺長をもつ木に対し、最長の単純パスを一つと、その長さを求める。
あわせて、各頂点からの最遠距離と、その値を最小にする**頂点**をすべて求める。

## API

`tree_diameter(n, edges)` に `TreeLengthEdge{u,v,length}` の列を渡す。
頂点は 0 始まりで、辺長を省略すると 1。返り値の各フィールドは次の通り。

- `length`, `path`: 木の直径と、一方の端点から他方までの頂点列。最長パスが複数あるときはその一つ。
- `eccentricity[v]`: 頂点 $v$ から最も遠い頂点への距離。
- `radius`, `centers`: 最遠距離の最小値と、それを達成する頂点番号の昇順列。辺の途中にある連続的な中心は対象外。

```cpp
#include "daily/tree/TreeDiameter.hpp"
int main() {
    using namespace eez::daily;
    std::vector<TreeLengthEdge> e = { {0, 1, 5}, {1, 2, 2}, {1, 3, 1} };
    auto d = tree_diameter(4, e);
    return !(d.length == 7 && d.centers == std::vector<int>{1} && d.radius == 5);
}
```

## 制約・計算量

距離は符号付き64ビット整数。負の辺長、または木でない入力は受け付けない。
最大のパス長（直径）が `int64_t` に収まらなければ `std::overflow_error`。
全辺長の総和が `int64_t` を超えても、直径が収まれば計算できます。
辺を通らない単一頂点のパスを許します。たとえば全辺長が $0$ なら、非空の木でも直径の復元結果は単一頂点になり得ます。
空木では直径・半径を $0$ とし、結果の列はすべて空になります。

頂点数を $N$ として時間・補助空間ともに $O(N)$。
任意の頂点から最遠の端点 $a$ を探し、$a$ の最遠頂点を $b$ とする。
各頂点 $v$ の最遠距離は $\max(d(v,a),d(v,b))$ に等しく、3 回の反復走査で全結果が得られる。
