---
title: トポロジカル順序と有向閉路
documentation_of: ../../daily/graph/TopologicalSort.hpp
---

## API

- `topological_sort(g, lexicographic=false)`：結果は `order`・`cycle`・`unique` を持つ。
- `acyclic()`：全頂点を並べられたか。`unique` は順序がちょうど一つのときのみ真（空グラフも真）。
- `cycle`：閉路を順方向に並べた頂点列。先頭は末尾に繰り返さない。DAG なら空。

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
