---
title: 関数グラフの閉路分解・ジャンプ・距離
documentation_of: ../../daily/graph/FunctionalGraph.hpp
---

各頂点の移動先が一つずつ定まった有向グラフに対して、指定回数進んだ先、指定頂点への初到達歩数、到達する閉路を求める。

## API

- `FunctionalGraph(next)`：$0$ 始まりの移動先を並べた整数列を渡す。入力はコピーし、空列も構築できます。移動先や照会する頂点・閉路番号が範囲外なら `std::out_of_range`。
- `jump(v, k)`：ちょうど $k$ 歩進んだ頂点。$k$ は `uint64_t`。`distance(v, w)`：$w$ に初めて到達するまでの歩数（到達不能は −1）。
- `depth(v)` と `entry(v)`：最初に閉路に入るまでの歩数と、そのときの頂点。閉路上では 0 と自分自身。
- `size()`、`cycle_count()` は頂点数・閉路数。`cycle_id(v)` で到達する閉路の番号を得る。
- `cycle(id)` は移動順の `span<const int>`。寿命はグラフに従う。閉路長はその `size()`。返される列の先頭や閉路番号を、頂点番号順とは仮定しないでください。

## 計算量

構築・領域 $\mathrm{O}(N)$、照会は最悪 $\mathrm{O}(\log(N+1))$。`jump(v,k)` は $k\geq\mathrm{depth}(v)$、`distance(v,w)` は $w$ が閉路上または別の閉路に属する場合に $\mathrm{O}(1)$。閉路情報の取得は $\mathrm{O}(1)$。

入次数が 0 の頂点を剥がし、残った各閉路を移動順に格納する。尾のジャンプには頂点ごとに一つのスキップ先を使う。辺ラベルを順に集約する場合は `FunctionalGraphFold` を使う。

```cpp
#include "daily/graph/FunctionalGraph.hpp"
#include <cassert>
using namespace eez::daily;
int main() {
    FunctionalGraph f(std::vector<int>{1, 2, 1, 2});
    assert(f.entry(0) == 1 && f.depth(0) == 1);
    assert(f.distance(0, 3) == -1 && f.jump(3, 3) == 2);
}
```
