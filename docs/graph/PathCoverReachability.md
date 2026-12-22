---
title: 少数のパスに分かれた DAG の到達判定・推移簡約
documentation_of: ../../fast/graph/PathCoverReachability.hpp
---

## 問題

依存関係を表す DAG と、全頂点をちょうど一度ずつ覆う有向パスが与えられる。頂点 $u$ から $v$ に到達できるか、$u$ から各パスの**どこ以降**に到達できるかを求める。たとえば複数の工程表がそれぞれ時間順のパスなら、ある作業から影響を受ける作業は、各工程表でひと続きの末尾になる。

## API

- `eez::fast::PathCoverReachability idx(n, edges, paths[, max_table_bytes])`：頂点は 0 始まり。`paths[c]` は空でない頂点列で、連続する 2 頂点間には実際の入力辺が必要。最小パス被覆でなくてよい。空グラフには空の被覆を渡す。
- `reachable(u,v)`：到達できるなら真。長さ 0 のパスも含む。`reachable_count(u)` は自分を含む到達頂点数。
- `path_count()`：パス数。`reachable_suffix(u,c)` はパス $c$ の到達可能な末尾を元の順序で参照する `span<const int>`。何も到達できなければ空。
- `reduction_edges()`：到達関係を保つために必要な辺（推移簡約）を端点の組で返す。平行辺はまとめる。返る参照・ビューは索引の存続中だけ使う。
- 不完全・不正な被覆や有向閉路は `invalid_argument`、範囲外の番号は `out_of_range`。任意の `max_table_bytes` は $N K$ 個の `int` の表**だけ**の予算。超過時は `length_error`。総メモリ制限ではない。

~~~cpp
#include "fast/graph/PathCoverReachability.hpp"
#include <cassert>
int main() {
    using Edge=std::pair<int,int>;
    const Edge edges[]{ {0,1}, {1,2}, {3,4}, {1,4}, {0,4} };
    const std::vector<int> paths[]{ {0,1,2}, {3,4} };
    eez::fast::PathCoverReachability g(5,edges,paths);
    assert(g.reachable(0,4) && !g.reachable(0,3));
    assert(g.reachable_count(0)==4);
    const auto s=g.reachable_suffix(0,1);
    assert(s.size()==1 && s.front()==4);
    assert(g.reduction_edges().size()==4); // 0→4 は 0→1→4 で代用できる
}
~~~

## 計算量・仕組み

頂点数 $N$、入力辺数 $M$、パス数 $K$、推移簡約の辺数 $R$ とする。

| 操作 | 計算量 |
|---|---|
| 被覆の検証・索引構築 | $O(N+M+K(N+R))$ 時間、$O(N+M+NK)$ 空間 |
| 到達判定・到達数・末尾の取得 | $O(1)$（末尾を列挙する時間はその長さに比例） |
| 簡約の取得 | $O(1)$ の参照。全辺の列挙は $O(R)$ |

各パス上で 1 頂点に届けば、それより後ろにも届く。そこで各頂点は、パスごとの「最初に届く位置」だけを持つ。逆トポロジカル順に頂点を処理し、出辺の行き先をトポロジカル順に調べる。すでに届く行き先なら、その辺は不要。未到達なら後の行き先から逆にそこへは戻れないため、その辺は簡約に必要で、行き先の表を成分ごとの最小値で併合する。その後で自分自身を加える。行き先順は入辺を逆引きして線形時間で作れる。

表の併合は簡約辺ごとに 1 回。同じパスへ 2 本の簡約辺は伸びないので $R \le NK$。被覆を別途求める時間は含まない。$K$ が大きいと表が重いので、[ビット集合版 DAGReachability](https://28q.github.io/eezCPLibrary/daily/graph/DAGReachability.hpp.html) の方が適する場合がある。

参考：[Kritikakis–Tollis, Fast Reachability Using DAG Decomposition (SEA 2023)](https://doi.org/10.4230/LIPIcs.SEA.2023.2)。

## 実測例

GCC 14.2、`-O3 -DNDEBUG -mno-avx -mno-avx2`、1 コア固定で 5 回交互に測った中央値。既存 `DAGReachability` と同じ到達判定 5 万組と全頂点の到達数を処理し、構築（本実装では渡された被覆の検証を含む）から数えた。被覆を探す時間は含まない。

| 頂点 / パス / 形状 | ビット集合版 | 本実装 |
|---|---:|---:|
| 18,000 / 8 / 均等 | 79.2 ms | 14.1 ms |
| 18,000 / 8 / 不均等 | 59.0 ms | 11.2 ms |
| 2,400 / 8 / 均等 | 1.16 ms | 1.25 ms |
| 2,400 / 300 / 均等 | 1.14 ms | 4.67 ms |

[再現用コード](https://github.com/28q/eezCPLibrary/blob/main/benchmarks/path_cover_reachability.cpp)。5 頂点 DAG の全列挙のほか、頂点番号とパス順をシャッフルしたケースで、到達判定・数・末尾・推移簡約を照合した。
