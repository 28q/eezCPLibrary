---
title: 少数端点の最小シュタイナー森 (SmallTerminalSteinerForest)
documentation_of: ../../daily/graph/SmallTerminalSteinerForest.hpp
---

非負重み付き無向グラフと、互いに連結にする必要のある頂点対の列が与えられる。対の順序は関係なく、選んだ同じ辺を何組で共用しても費用は一度だけ支払う。すべての対を連結にする最小重みの辺部分集合を求める。

## 問題例

複数の通信ペアを回線で結ぶ。ペアごとに別の木にするか、一部のペアで回線を共用するかも選び、全体の設置費用を最小にする。

## API

- `minimum_small_terminal_steiner_forest(n,edges,demands,max_states=2000000)`: `SteinerForestEdge{u,v,weight}` と連結を求める端点対の列を渡す。
- `SmallTerminalSteinerForest{weight,edges}`: 最小総重みと選んだ入力辺 ID の昇順列。連結要求を満たせなければ `nullopt`。
- 各需要対は連結にするが、無関係なグループを分離する必要はない。同一頂点同士の要求は無視する。
- 異なる実質端点（端点が異なる要求に一度でも現れる頂点）の数 $K$ は 16 以下。要求の重複や並び順は端点数を増やさない。状態数 $N\cdot 2^K$ が `max_states` 以下であること（超過は std::length_error）。実質端点が 0 なら検査後に費用 0・空集合を返し、状態表を作らない。
  同一頂点同士の要求でも端点 ID は検査する。辺・要求の範囲外の頂点は `std::out_of_range`。辺重みの総和は `INT64_MAX` 以下（使用しない自己ループも含み、超過は `std::overflow_error`）。
- 平行辺・自己ループ・非連結グラフに対応。復元の最後に閉路を取り除くので、戻り値の辺集合は森。同じ費用の複数解の中で、辺数最小や ID 列の辞書順最小を保証するわけではない。

実行可能な森の各連結成分は、要求グループの分割を一つ定めます。逆に分割の各組を結ぶ最小木を合併すれば、全要求を満たします。共通の辺は一度だけ残し、不要な閉路も取り除けます。

## 計算量

時間 $O(N3^K+2^K(N+M)\log(N+M+2)+3^G+P\alpha(N))$、領域 $O(N2^K+M+2^G)$。
$N,M$ は頂点数・辺数、$K$ は実質的な要求端点数、$G$ は要求の推移的なグループ数、$P$ は重複と同一頂点の組も含む要求数。実質端点がなければ時間 $O(1+N+M+P)$、追加領域 $O(1+N+M)$ で返る。全端点を一つのグループとする場合は、[Library Checker: Minimum Steiner Tree](https://judge.yosupo.jp/problem/minimum_steiner_tree) に対応します。 C++20、AVX2 不要です。

連結を要求する頂点対をグループ化する。端点部分集合ごとの最小シュタイナー木を前処理し、どのグループを同じ木にまとめるかを部分集合 DP で決める。

```cpp
#include "daily/graph/SmallTerminalSteinerForest.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const std::vector<SteinerForestEdge> edges{ {0, 1, 1}, {2, 3, 1}, {1, 2, 100} };
    const std::vector<std::pair<int,int>> demands{ {0, 1}, {2, 3} };
    const auto result = minimum_small_terminal_steiner_forest(4, edges, demands);
    assert(result && result->weight == 2 && result->edges.size() == 2);
}
```
