---
title: カクタス森の全頂点からの距離＋頂点重みの最小値・最大値
documentation_of: ../../fast/graph/CactusDistanceExtrema.hpp
---

## 問題

非負の辺長を持つ無向カクタス森が与えられる。行き先にできる頂点 $v$ には符号付きの追加費用 $p_v$ がある。各頂点 $u$ について、到達可能で行き先にできる頂点 $v$ の中から、**最短路距離に追加費用を足した値**

$$
\operatorname{dist}(u,v)+p_v
$$

を最小または最大にする値と行き先を求める。最大化する場合も $\operatorname{dist}$ は最短路距離であり、最長路ではない。自分自身を行き先に許すかは指定できる。

ここで扱うカクタス森は、各二重連結成分が橋または単純な閉路となるグラフ。異なる閉路は1頂点で接してもよい。2本の平行辺は長さ2の閉路として扱い、自己ループは不可。

## API

`S = eez::fast::CactusDistanceExtrema` とする。

| 呼び出し・型 | 意味 |
| --- | --- |
| `S cactus(n, edges)` | `Edge{u,v,length}` の無向グラフを前処理。頂点は0始まり。辺長は `uint64_t` で0可。 |
| `cactus.solve(prizes, objective, exclude_self=false)` | 頂点ごとの最適値と行き先を返す。`prizes[v]` は `optional<int64_t>`。指定なしの頂点は行き先にしない。 |
| `cactus.solve(objective, exclude_self=false)` | 全頂点を費用0の行き先として集計する。 |
| `Objective::minimum / maximum` | 最小と最大。 |
| `Result{score,vertex}` | 得点は符号付き128ビット、行き先は頂点番号。同点なら頂点番号が小さい方。行き先がなければ `vertex=-1`（`if (result)` で判定可）。 |

`prizes` を渡す場合は頂点数と同じ長さが必要。負の頂点数、カクタスの条件を満たさないグラフ、不正な費用列は `std::invalid_argument`。範囲外の辺端点は `std::out_of_range`。頂点数は `INT_MAX` 未満で、頂点数と辺数の2倍の和は `INT_MAX` 以下。C++20 と128ビット整数に対応した GCC/Clang が必要。

## 計算量と仕組み

頂点数を $N$、辺数を $M$ とし、前処理・1回の集計はそれぞれ $O(N+M)$ 時間・領域。同じトポロジーで、追加費用や行き先の集合を変えて集計できる。

1. 頂点と二重連結成分の間に辺を張った森を作る。互いに接する成分をまたぐ最短路は、その共有頂点を通る。
2. 頂点では、各隣接成分から届く候補と自分の候補の上位2つを保持する。渡し先の側から来た候補を除外して、その成分に送り返す。最後の答えでのみ自分を除外する。
3. 閉路では、時計回り・反時計回りのそれぞれで、周長の半分以下の距離で入る候補を走査する。単調キューで最良の候補を保ち、始点と同じ入口を除外する。短い閉路では全ての組を直接比較する。

木だけで全行き先の追加費用が0のとき、通常の離心率を出す専用実装 [TreeDiameter](https://28q.github.io/eezCPLibrary/daily/tree/TreeDiameter.hpp.html) の方が速い場合がある。

## 使用例

~~~cpp
#include "fast/graph/CactusDistanceExtrema.hpp"
#include <cassert>
int main() {
    using S=eez::fast::CactusDistanceExtrema;
    std::vector<S::Edge> edges{ {0,1,5}, {1,2,4}, {2,0,100} };
    S g(4,edges);
    std::vector<S::Prize> p{3,std::nullopt,-8,std::nullopt};
    auto a=g.solve(p,S::Objective::minimum);
    assert(a[0] && a[0].score==1 && a[0].vertex==2);
    assert(!a[3]); // 孤立していて、自分も行き先として無効。
}
~~~

## 実測

`benchmarks/cactus_distance_extrema.cpp` で、同じ木上の処理のうち閉路を区間最大木で処理する独立実装と全ての得点・行き先を照合した。7万頂点、符号付き費用、GCC 14 `-O3 -mno-avx -mno-avx2`、固定シード、前処理込み、交互5回の中央値。

| 構成 | 比較実装 | 本実装 |
| --- | ---: | ---: |
| 1本の長い閉路 | 103 ms（区間最大木） | 49.5 ms |
| 三角形の列 | 90.3 ms（各閉路で全組を比較） | 69.2 ms |
| 19頂点程度の閉路の列 | 50.5 ms（区間最大木） | 43.3 ms |
| 木だけ・全て費用0の離心率 | 14.4 ms（TreeDiameter） | 64.9 ms |

最後の行では専用実装が速い。長い閉路の行では、前処理を除いた集計も68.6 msから17.1 msになった。
