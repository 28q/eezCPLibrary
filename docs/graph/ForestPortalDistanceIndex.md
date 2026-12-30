---
title: 指定頂点集合を除くと森になるグラフの頂点対最短距離
documentation_of: ../../fast/graph/ForestPortalDistanceIndex.hpp
---

## 問題

非負重み付き無向グラフと、除くと残りが森になる特別頂点の集合が与えられる。
各頂点対の最短距離を求める。特別頂点の一部を通行禁止にした問い合わせも、
同じ禁止集合ごとにまとめて処理できる。

例えば木に少数の辺を追加したグラフなら、追加辺ごとに片方の端点を選ぶと条件を満たす。
特別頂点を見つける処理はこのライブラリには含まない。

## API

`#include "fast/graph/ForestPortalDistanceIndex.hpp"`、名前空間は `eez::fast`。

- `ForestPortalDistanceIndex(n, edges, portals, options)`：
  頂点は $0$ 始まり、辺は `ForestPortalEdge{u,v,weight}`。`weight` は `uint64_t`。
  `portals` は相異なる特別頂点の番号。非負の自己ループは無視する。
  特別頂点に接続する平行辺は許すが、残りの森に平行辺を含めることはできない。
- `distance(u,v)`：全頂点が通行可能なときの最短距離。到達不能は `nullopt`。
- `distances_avoiding(queries, blocked_portals)`：
  `ForestPortalQuery{u,v}` を入力順に処理する。禁止集合は特別頂点の番号からなる（重複可）。
  禁止された頂点が始点・終点なら、同じ頂点への照会でも `nullopt`。
  禁止されていない頂点自身への距離は 0。
- `size()` は頂点数、`portal_count()` は特別頂点数。
  `ForestPortalDistanceOptions{max_distance_cells}` で恒久的な距離表のセル数を制限できる。
  既定は 800 万セル。

戻り値の距離は `ForestPortalDistanceIndex::Distance`（符号なし 128 ビット）。
64 ビットを超える最短距離も失われない。頂点番号の範囲外は `out_of_range`、
負の頂点数・重複特別頂点・非特別頂点を禁止する指定・森の条件違反は `invalid_argument`。
内部用の根を追加できない頂点数またはセル上限を超えた場合は `length_error`。
グラフは静的で、構築後は入力を借用しない。

~~~cpp
#include "fast/graph/ForestPortalDistanceIndex.hpp"
#include <cassert>

int main() {
    using namespace eez::fast;
    const ForestPortalEdge e[]{ {0,1,9}, {1,4,1}, {4,3,2}, {2,3,1} };
    const int portal[]{4};
    const ForestPortalDistanceIndex index(5,e,portal);
    assert(index.distance(0,2)==13);
    const ForestPortalQuery q[]{ {0,2}, {0,1}, {4,4} };
    const auto blocked=index.distances_avoiding(q,portal);
    assert(!blocked[0] && blocked[1]==9 && !blocked[2]);
}
~~~

## 仕組み

特別頂点 $p$ と隣接した森の各頂点を、その接続辺の長さで初期化する。
森を子から親・親から子の 2 順に走査すれば、別の特別頂点を通らない $p$ から各頂点への距離が求まる。
ここから、途中で他の特別頂点を通らずに特別頂点同士を結ぶ距離も得られる。

特別頂点だけの小さいグラフに Floyd–Warshall 法を適用する。
全頂点が通行可能な場合は、特別頂点間の最短距離を初期値として森をもう一度 2 順に走査する。
すると任意の照会を「森だけの経路」または「どれか 1 個の特別頂点を経由する経路」で答えられる。

禁止集合がある場合は、その特別頂点を中継点に含めずに小さいグラフの最短距離を更新する。
始点から最初の特別頂点・最後の特別頂点から終点には、他の特別頂点を通らない距離を使う。

## 計算量

頂点数 $N$、辺数 $M$、特別頂点数 $K$、特別頂点と森を結ぶ辺数 $A$ とする。

- 構築 $O(M+N\alpha(N)+K(N+A)+K^3)$。$\alpha$ は森の検証に使う Union-Find の逆 Ackermann 関数。
  構築中の領域は $O(N+M+KN+K^2)$、保持する領域は $O(N+KN+K^2)$。
- 全頂点が使える照会は $O(K+\log N)$。片端が特別頂点なら $O(1)$。
- 禁止集合を固定した一括照会は、小さいグラフの再計算 $O(D+K^3)$ と、1 件あたり $O(K^2+\log N)$。
  $D$ は重複を含む禁止頂点リストの長さ。$Q$ 件の答えを含め、追加領域は $O(K^2+Q)$。

## 実測

`benchmarks/forest_portal_distances.cpp`、GCC 14、`-O3 -DNDEBUG -mno-avx -mno-avx2`。
同じ CPU に固定した 3 回の中央値（ms）。比較先も特別頂点を用い、各特別頂点からの距離だけを
Dijkstra 法で前処理して同じ照会に答える。禁止集合付きでは集合ごとにその前処理をやり直す。

| 頂点数・特別頂点数・照会数・条件 | 本実装 | 特別頂点ごとの Dijkstra | 照会ごとの Dijkstra |
| --- | ---: | ---: | ---: |
| 100,000・14・120,000、接続辺が少ない | 96.0 | 242 | 未計測 |
| 100,000・18・120,000、接続辺が多い | 134 | 538 | 未計測 |
| 100,000・18・6、接続辺が多い | 98.3 | 516 | 80.4 |
| 45,000・14・81,000、3 種類の禁止集合 | 97.3 | 241 | 未計測 |

最初の行の構築は 68.7 ms 対 209 ms、照会は 27.5 ms 対 32.7 ms。
禁止集合の行では本実装の構築は 26.2 ms、3 集合での再計算と照会は合計 68.3 ms。
照会が少ない場合は、全体を前処理せず終点到達で止める Dijkstra の方が速いことがある。

検索例：木に少数の辺、フィードバック頂点集合、特別頂点を避ける最短経路、near-tree distance。
