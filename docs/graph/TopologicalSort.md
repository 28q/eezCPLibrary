---
title: トポロジカル順序と有向閉路
documentation_of: ../../daily/graph/TopologicalSort.hpp
---

有向グラフに対して、すべての辺が前から後ろへ向かう頂点順序と、その一意性を求める。そのような順序が存在しなければ、閉路を一つ求める。

## API

- `topological_sort(g, lexicographic=false)`：$0$ 始まりの隣接リストを渡す。頂点数は `int` に収まること。自己ループ・平行辺を許し、範囲外の端点は `std::out_of_range`。
  `order` は得られた頂点順序。DAG で `lexicographic=true` なら辞書順最小。
  閉路があるとき、`order` は入次数 $0$ の頂点を順に除去できた分だけを含みます。閉路に含まれない頂点でも、閉路から到達できるなら残ります。
- `acyclic()`：全頂点を並べられたか。`unique` は順序がちょうど一つのときのみ真（空グラフも真）。
- `cycle`：閉路を順方向に並べた頂点列。末尾から先頭への辺もあり、先頭を末尾に繰り返しません。
  自己ループならその頂点一つ。DAG なら空です。

## 計算量

通常 $\mathrm{O}(N+M)$、辞書順最小 $\mathrm{O}(M+N\log N)$、補助領域 $\mathrm{O}(N)$。

入次数 0 の候補が同時に二つあれば順序は一意でない。残った頂点から入辺を逆にたどると閉路に入る。

```cpp
#include "daily/graph/TopologicalSort.hpp"
#include <cassert>
using namespace eez::daily;
int main() {
    auto a = topological_sort({ {2}, {2}, {} }, true);
    assert(!a.unique && (a.order == std::vector<int>{0, 1, 2}));
    assert(!topological_sort({ {1}, {0} }).acyclic());
}
```
