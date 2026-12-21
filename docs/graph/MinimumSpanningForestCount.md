---
title: 最小全域森の個数
documentation_of: ../../daily/graph/MinimumSpanningForestCount.hpp
---

符号付き辺重みを持つ無向多重グラフに対し、各連結成分の全域木を選ぶ最小総重みの森の個数を求める。

並行辺は入力辺番号で区別する。自己ループは選ばれない。孤立頂点や空グラフの選び方は 1 通り。辺重みは比較するだけなので、最小総重みを型に収める必要はない。

## API

`count_minimum_spanning_forests<Field>(n, edges)` に `KruskalEdge{u,v,weight}` の列を渡す。
- `count`：体 `Field` 上での個数。体演算は厳密なものを指定します。合成数を法とする一般の剰余環では、非零元の逆元がないため同じ方法は使えません。
  素数を法とする `ModInt` なら、返るのはその法での剰余です。剰余が $0$ でも全域森が存在しないことを意味しません。
- `components`: 入力の連結成分数。グラフが連結なら `count` は最小全域木の個数になる。

## 計算量

同じ重みの辺群を処理する直前に、より軽い辺でできた成分を縮約する。各辺群の縮約グラフの連結成分ごとに、行列木定理で得た個数を掛ける。同じ重みの辺が複数ない場合は、縮約グラフや行列を作らずに Kruskal の併合だけを行います。行列木定理で使う各正方行列の次数を $k_i$ として時間 $O(M\log M+N+\sum_i k_i^3)$、領域 $O(N+M+\max_i k_i^2)$。辺数が $1$以下なら、その整列費用は入力走査に含まれる。

```cpp
#include "daily/graph/MinimumSpanningForestCount.hpp"
#include "daily/math/ModInt.hpp"
int main() {
    using F=eez::daily::ModInt<998244353>;
    std::vector<eez::daily::KruskalEdge> e={ {0,1,2},{1,2,2},{2,0,2} };
    auto ans=eez::daily::count_minimum_spanning_forests<F>(3,e);
    return !(ans.components==1 && ans.count.value()==3);
}
```
