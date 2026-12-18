---
title: トポロジカル順序の個数・順位・選択
documentation_of: ../../daily/graph/TopologicalOrderIndex.hpp
---

22 頂点以下の有向グラフに対し、トポロジカル順序の総数、辞書順の順位と指定順位の順序を求める。

自己ループや閉路を含むグラフでは順序の個数は 0。並行辺を許す。0 頂点なら空列が一つの順序。順位は頂点番号による辞書順で 0 始まり。空グラフでは `kth(0)` が空列を返し、その順位は `{value=0,excess=false}`。

## API

`TopologicalOrderIndex(n, edges)` に有向辺を渡す。$N$ が $0$ から $22$ の範囲外なら `std::invalid_argument`、辺の端点が範囲外なら `std::out_of_range`。
- `count()` と `rank(order)` は `{value,excess}` を返す。真値が符号なし64ビットの最大値を超える場合のみ `excess=true` で、値を最大値に飽和させる。
- `kth(k)`: 符号なし64ビット順位の順序。存在しなければ `nullopt`。
- `rank` に頂点数と長さが異なる列、同じ頂点を繰り返す列、範囲外頂点を含む列、または辺の先行条件を破る列を渡すと `std::invalid_argument`。

総数が符号なし64ビットの最大値を超える場合も、その最大値以下の順位を kth で指定できる。
総数の excess と指定した順序の順位の excess は別々に判定する。


## 計算量

前処理は時間 $O(1+M+N2^N)$、領域 $O(2^N+N)$。個数照会は $O(1)$、順位と選択は各 $O(1+N^2)$。照会から返す順序列は $O(N)$ 要素。既に置いた頂点集合ごとの遷移で数える。閉路があって順序数が $0$ の場合も、構築では全頂点集合の表を作ります。

```cpp
#include "daily/graph/TopologicalOrderIndex.hpp"
int main() {
    std::vector<std::pair<int,int>> e={ {0,2},{1,2} };
    eez::daily::TopologicalOrderIndex x(3,e);
    return !(x.count().value==2 && x.kth(1)==std::vector<int>{1,0,2});
}
```
