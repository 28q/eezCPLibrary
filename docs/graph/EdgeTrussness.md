---
title: k-truss 分解：各辺を支える三角形
documentation_of: ../../fast/graph/EdgeTrussness.hpp
---

## 問題

単純無向グラフが与えられる。各辺 $e$ に対して、次を満たす最大の整数 $k$ を求める：$e$ を含む部分グラフを取り、その**すべての辺**が、部分グラフの中の少なくとも $k-2$ 個の三角形に属するようにできる。

元のグラフで辺ごとに三角形を数えるだけでは足りない。たとえば 2 個の三角形が 1 辺を共有する場合、共有辺は最初 2 個の三角形に属するが、どの辺も 4-truss には残らない。

## API

- `eez::fast::edge_trussness(n, edges)`：0 始まりの端点番号の組を渡す。入力辺と同じ順序の `vector<int>` が返る。三角形に属さない辺の値は 2。
- $k\ge2$ に対し、返値が $k$ 以上の辺だけを選ぶと $k$-truss に残る全辺になる。必要ならその後に連結成分に分ける。
- 負の頂点数、自己ループ、平行辺（端点を逆順にした重複を含む）は `invalid_argument`、頂点番号の範囲外は `out_of_range`。`KCoreDecomposition` と同じく辺数は `INT_MAX/2` 以下。

~~~cpp
#include "fast/graph/EdgeTrussness.hpp"
#include <cassert>
int main() {
    using Edge = std::pair<int,int>;
    const Edge e[]{ {0,1}, {1,2}, {2,0}, {0,3}, {1,3}, {3,4} };
    const auto k = eez::fast::edge_trussness(5,e);
    assert(k == std::vector<int>({3,3,3,3,3,2}));
}
~~~

## 計算量・仕組み

頂点数 $N$、辺数 $M$、退化度 $d$、三角形数 $T$ に対し、時間 $O(N+Md)$、空間 $O(N+M+T)$。完全グラフでは三角形が $\Theta(N^3)$ 個あり、省メモリ版ではない。接続表だけで三角形ごとに整数 6 個を使う。

1. [退化順序](https://28q.github.io/eezCPLibrary/daily/graph/KCoreDecomposition.hpp.html) の前から後ろへ辺を向けると、どの頂点からも出る辺は高々 $d$ 本。$u\to v\to w$ に対し $u\to w$ の有無をマークで調べると、各三角形を順序通りに一度だけ列挙できる。
2. 列挙を 2 回行い、辺ごとの三角形数と、各三角形の残り 2 辺の ID を隙間のない配列に保存する。$T\le Md$ である。
3. 三角形数の小さい辺からバケット順に除く。他の 2 辺がまだ残っていれば、三角形を壊すのは今回が最初。その 2 辺の支持数を 1 減らす。ただし現在のレベル $s$ より下には下げない。$s$ 未満の辺を取り終えた直後の部分グラフでは全辺が $s$ 個以上に支持されていたので、この段階で除かれる辺には $s+2$ を返す。$s+3$ 以上を維持できる辺は、このレベルの連鎖削除では失われない。辺の移動は 1 回 $O(1)$、全接続を 1 回ずつ読む。

参考：[Wang–Cheng, Truss Decomposition in Massive Networks](https://vldb.org/pvldb/vol5/p812_jiawang_vldb2012.pdf)、[Chiba–Nishizeki, Arboricity and Subgraph Listing Algorithms](https://doi.org/10.1137/0214017)。本実装はインメモリ版で、外部記憶向けアルゴリズムではない。

## 実測例

GCC 14.2、`-O3 -DNDEBUG -mno-avx -mno-avx2`、1 コア固定、5 回中央値。次数順で三角形を列挙し、ヒープで支持数を更新する比較実装に対して、全辺の出力が一致することを確認した。入力生成を除き前処理も含む。

| 入力 | 頂点 / 辺 | 比較実装 | 本実装 |
|---|---:|---:|---:|
| 規則的な疎グラフ | 9,000 / 81,000 | 80.8 ms | 41.1 ms |
| 密度を混ぜたグラフ | 6,500 / 137,502 | 158 ms | 89.5 ms |
| 重なるクリーク | 235 / 21,995 | 90.2 ms | 71.3 ms |
| 三角形のない二部グラフ | 15,000 / 129,846 | 13.3 ms | 20.4 ms |

[再現用コード](https://github.com/28q/eezCPLibrary/blob/main/benchmarks/edge_trussness.cpp)。退化順序の構築にも費用がかかるので、一律に高速なわけではない。
