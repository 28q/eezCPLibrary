---
title: 最少本数の辺で橋を解消
documentation_of: ../../daily/graph/BridgeAugmentation.hpp
---

連結な無向多重グラフに対し、追加後のグラフに橋が一本も残らないような最少本数の追加辺を求める。

自己ループと平行辺を含むグラフを扱います。追加辺にも平行辺を使えます。
単純グラフのままにする制約はありません。たとえば 2 頂点 1 辺では元の辺と同じ端点対を 1 本追加します。
頂点番号は $0$ 始まり。空グラフ、または橋が既にない連結グラフでは空列を返します。

## API

`augment_bridges(n, edges)` は追加する無向辺の頂点対を返す。非空で非連結、または頂点数が負なら `std::invalid_argument`。範囲外の辺端点は `std::out_of_range`。追加辺だけを返し、元の辺は結果に含めません。

## 計算量

時間・領域ともに $O(N+M)$。辺二重連結成分を縮約し、橋の木の DFS 葉順を作る。葉の個数 $L$ が奇数なら最初の葉を末尾にも加えて、列の向かい側の葉を結ぶ。非自明な橋の木では $\lceil L/2\rceil$ 本が必要十分。

```cpp
#include "daily/graph/BridgeAugmentation.hpp"
int main() {
    std::vector<std::pair<int,int>> e = { {0,1},{1,2}};
    return eez::daily::augment_bridges(3,e).size()!=1;
}
```
