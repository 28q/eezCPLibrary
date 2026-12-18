---
title: 強連結成分分解と縮約 DAG
documentation_of: ../../daily/graph/StronglyConnectedComponents.hpp
---

## API

- `scc_ids(g)`：`{count, id}`。2 頂点の番号が等しいとき、かつそのときに限り互いに到達できる。
- `strongly_connected_components(g)`：`{id, groups, dag}`。成分番号を昇順に走査すれば、そのまま縮約 DAG 上で DP できる。
- `groups[c]` は頂点番号順。`dag[c]` の順序は未規定だが、同じ行に同じ隣接成分は現れない。

## 計算量

時間・領域 $\mathrm{O}(N+M)$。

頂点数を $N$、辺数を $M$ とする。2 回の DFS は反復的に実行する。

```cpp
#include "daily/graph/StronglyConnectedComponents.hpp"
#include <cassert>
using namespace eez::daily;
int main() {
    auto s = strongly_connected_components({ {1}, {0, 2, 2}, {} });
    assert(s.id[0] == s.id[1] && s.id[1] < s.id[2]);
    assert(s.dag[s.id[0]].size() == 1);
}
```
