---
title: 無向グラフの厳密な最小彩色
documentation_of: ../../daily/graph/ExactGraphColoring.hpp
---

無向グラフに対し、隣り合う頂点に異なる色を割り当てる最少色数と、それを達成する彩色を求める。

頂点数は 0 以上 63 以下。自己ループまたは頂点数上限違反は `std::invalid_argument`、範囲外の端点は `std::out_of_range`。並行辺は単辺と同様に扱う。最悪計算量は指数的なので、63 頂点すべてを高速に解けるとは限らない。

## API

`exact_graph_coloring(n, edges)` に無向辺を渡す。結果の `color_count` が最少色数、`color[v]` が頂点 $v$ の色番号（0 始まり）。頂点がなければ色数 0・配列空。頂点があれば辺がなくても色数は 1 以上。最適な色列が複数ある場合、辞書順最小などは保証しない。

## 計算量

DSATUR で次の頂点を選ぶ分枝限定法。貪欲彩色の上界と実際のクリークの下界で枝を刈る。探索は最悪 $O(N^{N+1})$、追加領域 $O(N)$。入力の読み込みは $O(M)$、貪欲な初期上下界の構築は最悪 $O(N^3)$（$M$ は重複を含む入力辺数）。

```cpp
#include "daily/graph/ExactGraphColoring.hpp"
int main() {
    std::vector<std::pair<int,int>> e={ {0,1},{1,2},{2,0} };
    auto c=eez::daily::exact_graph_coloring(3,e);
    return !(c.color_count==3 && c.color[0]!=c.color[1]);
}
```
