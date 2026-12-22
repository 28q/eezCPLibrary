---
title: 次数列からの単純グラフ構成
documentation_of: ../../daily/graph/GraphDegreeRealization.hpp
---

各頂点の次数を指定した整数列に対し、指定通りの次数を持つ単純無向グラフが存在するか判定し、一つ構成する。

頂点番号は 0 始まり。自己ループや平行辺を使わない。連結性は条件に含まない。

## API

`realize_graph_degrees(degrees)`: 頂点 $v$ の次数を `degrees[v]` で指定する。
条件を満たす無向辺 `(u,v)` の列を返す。各辺の両端の大小関係や辺列の順序は規定しない。実現できる場合、辺数は次数和の半分。負の次数や $N$ 以上の次数、奇数の次数和、その他の実現不能な列では `std::nullopt`。空列や全要素 0 の列は成功し、空の辺列を返す。
頂点数が `int` に収まらない入力は `std::length_error`。

## 計算量

頂点数 $N$、非負な入力の次数和 $S$、正の次数を持つ頂点数 $P$ とする。
時間 $O(N+S\log P)$（$P\ge2$）。$P\le1$ では $O(N)$。ヒープには正の残り次数を持つ頂点だけを入れるので、全要素が $0$ なら走査のみ。
入力と構成途中の辺列を除く作業領域は $O(P)$、辺列を含めると $O(P+S)$。正次数の頂点がなければ追加領域は定数。
残り次数の最大の頂点を、残り次数が大きい他の頂点から順に結ぶ Havel–Hakimi 法を使う。

```cpp
#include "daily/graph/GraphDegreeRealization.hpp"
int main() {
    std::vector<int> d{2,2,2,0};
    auto r=eez::daily::realize_graph_degrees(d);
    return !(r && r->size()==3);
}
```
