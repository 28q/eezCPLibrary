---
title: 辺追加に伴う強連結成分の併合イベント
documentation_of: ../../daily/graph/incremental_scc_events.hpp
---

有向辺を入力順に追加すると、強連結成分は合体するが分裂しない。
追加のたびに全成分を返す代わりに、成分が合体する時刻と頂点の組を列挙する。
Union-Find と併用して、成分ごとの集約値も更新できる。辺列は事前に全て渡す。

## API

- `incremental_scc_events(n, edges)`：
  頂点数 `n`、0 始まりの有向辺の `std::vector<std::pair<int,int>>` を受け取り、
  `std::vector<IncrementalSccEvent>` を返す。
- イベントは `{prefix, u, v}`。先頭 `prefix` 本を追加した時点で
  頂点 `u` と `v` の成分を結合する。
  `u,v` は元グラフの頂点番号だが、対応する直接の辺があるとは限らない。
- 最初は全頂点を別成分とし、先頭 `p` 本までの強連結成分が知りたければ、
  `prefix <= p` のイベントを全て適用する。
  イベントは時刻順。同時刻を適用し切るまでの途中状態には意味がない。
- 自己ループや多重辺を渡せる。自己ループを含む全辺が時刻の数え方に入る。
  `n < 0` は `std::invalid_argument`、端点が不正なら `std::out_of_range`、
  辺数が `INT_MAX` を超えれば `std::length_error`。

```cpp
#include "daily/graph/incremental_scc_events.hpp"

int main() {
    const std::vector<std::pair<int, int>> edges{ {0, 1}, {1, 2}, {2, 0} };
    const auto events = eez::daily::incremental_scc_events(3, edges);
    // 3 本目で 3 頂点が一つの成分になるので、併合は同時刻に 2 回。
    return events.size() == 2 && events[0].prefix == 3
           && events[1].prefix == 3 ? 0 : 1;
}
```

### 原理と計算量

辺追加時刻を分割統治する。中点の強連結成分に対し、左側では
成分内で中点までに追加された辺だけを残す。右側では各成分を縮約し、
まだ追加していない辺を含め、成分間の辺だけを残す。
頂点番号は縮約前の代表を保持し、葉で実際に必要な併合を出力する。

$n$ 頂点、$m$ 辺として $O(n+m\log(m+1))$ 時間、$O(n+m)$ 空間。
親の作業領域を子への再帰前に解放し、各辺は同じ深さの高々一つの問題に属する。
強連結成分探索は反復的で、時刻の分割統治の再帰深さは $O(\log(m+1))$。
