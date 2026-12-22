---
title: 辺列の区間における連結成分数・二部性
documentation_of: ../../fast/graph/EdgeRangeConnectivity.hpp
---

## 問題

無向辺の列が与えられる。各問い合わせの半開区間 $[l,r)$ にある辺だけを使うとき、
連結成分数、全域森の辺数、閉路階数を求める。端点の組を指定して連結性を調べることもできる。

各辺に $0$ または $1$ が付く場合は、辺 $(u,v,p)$ を条件 $x_u\oplus x_v=p$ とみなす。
条件を満たせない連結成分の個数や、2 頂点間の等しさ・異なりを求める。
全辺で $p=1$ とすれば、通常の二部性判定になる。

## API

`#include "fast/graph/EdgeRangeConnectivity.hpp"`、名前空間 `eez::fast`。
頂点は $0$ 始まり。空区間、平行辺、自己ループを許す。孤立点も成分数に含む。

- `EdgeRangeConnectivityIndex(n, edges)`：`EdgeRangeEdge{u,v}` の列を前処理する。
  `query(l,r)` は `{components,forest_edges,cycle_rank}` を返す。
  閉路階数は $$r-l-\text{forest\_edges}$$。多重辺と自己ループも数え、`acyclic()` は階数が 0 かを返す。
- `last_redundant_left(i)`：辺 $i$ の両端が $[l,i)$ だけで連結である最大の $l$。
  存在しなければ `nullopt`。自己ループなら $i$。
  これは端点間の連結性の閾値で、入力上の重みではない。
- `EdgeRangeParityIndex(n, edges)`：`EdgeRangeParityEdge{u,v,parity}` の列を前処理する。
  `query(l,r)` は `{graph,inconsistent_components}` を返す。
  `consistent()` は矛盾する成分がないかを返す。`parity` の既定値は `true`。
- `edge_range_connected(n, edges, queries)`：
  `EdgeRangeEndpointQuery{l,r,u,v}` をまとめて処理し、入力順に連結かを返す。
- `edge_range_parity_relations(n, edges, queries)`：
  各組の関係を `disconnected`、`same`、`opposite`、`inconsistent` のいずれかで返す。
  連結成分が矛盾していれば、頂点の組が同じでも `inconsistent`。
  別成分なら一方が矛盾していても `disconnected`。

成分数と閉路階数の問い合わせは、構築後に任意の順番で呼べる。端点照会は一括処理する。
どちらのクラスも入力列を借用せず、`size()` は辺数を返す。
頂点・区間・辺番号の範囲外は `out_of_range`、負の頂点数は `invalid_argument`。
辺数と森の補助ノードを含むノード数は符号付き 32 ビットの上限まで。
パリティ版は頂点数・辺数を 2 倍にした表現にも同じ上限が適用される。
上限を超える場合は `length_error`。

~~~cpp
#include "fast/graph/EdgeRangeConnectivity.hpp"
#include <cassert>

int main() {
    using namespace eez::fast;
    const EdgeRangeEdge edge[]{ {0,1}, {1,2}, {0,2}, {2,2} };
    const EdgeRangeConnectivityIndex g(4,edge);
    const auto first=g.query(0,3);
    assert(first.components==2 && first.forest_edges==2 && first.cycle_rank==1);
    assert(g.last_redundant_left(2)==0);
    assert(g.query(1,3).acyclic());
    assert(g.query(3,4).cycle_rank==1); // 自己ループ

    const EdgeRangeParityEdge sign[]{ {0,1,0}, {1,2,1}, {0,2,0}, {2,2,0} };
    const EdgeRangeParityIndex g2(4,sign);
    assert(g2.query(0,3).inconsistent_components==1);
    assert(g2.query(1,3).consistent());
    const EdgeRangeEndpointQuery q[]{ {0,3,0,1}, {1,3,0,1}, {0,3,0,3} };
    const auto rel=edge_range_parity_relations(4,sign,q);
    using R=EdgeRangeParityRelation;
    assert(rel[0]==R::inconsistent && rel[1]==R::opposite && rel[2]==R::disconnected);
}
~~~

## 仕組み

各時点で、新しい辺を優先する全域森を持つ。新しい辺 $i$ が閉路を作るなら、
その閉路の最も古い辺 $d_i$ と交換する。元から別成分なら $d_i=-1$、自己ループなら $d_i=i$ とする。
この森から辺番号 $l$ 未満を除いた森は、辺列を $l$ から始めたときの連結性を保つ。

したがって $i$ が $[l,r)$ の全域森の階数を増やすのは $d_i<l$ のときだけ。
$[l,r)$ にある閾値のうち $l$ 未満のものを、ビット列に詰めた Wavelet Matrix で数える。
端点照会では右端を小さい順に処理し、現在の森のパスで最も古い辺と $l$ を比較する。

パリティ付きの場合は、各頂点を $(v,0),(v,1)$ に複製し、
各辺を $(u,b)$ と $(v,b\oplus p)$ の間の辺 2 本で表す。
矛盾のない成分は複製後に 2 成分、矛盾がある成分は 1 成分になる。
元の全域森の階数が $a$、複製したグラフの階数が $b$ なら、矛盾する成分数は $b-2a$。
辺列全体に矛盾がなければ、その部分区間にも矛盾はないため、成分数用の複製した表は作らない。

## 計算量

頂点数 $N$、辺数 $M$、端点照会数 $Q$ とする。
小さい入力でも対数項は少なくとも定数時間とする。

- 成分数・閉路階数・矛盾成分数の表の構築は $O(N+M\log N+M\log M)$。
  1 区間の集計は $O(\log M)$、`last_redundant_left` は $O(1)$。
  構築中は $O(N+M)$ ワードの作業領域を使い、完成後は $O(M)$ ワードと $O(M\log M)$ ビットを保持する。
- 一括端点照会は $O(N+(M+Q)\log N+Q\log Q)$。入力列を除く作業領域は $O(N+Q)$。

各辺に生存時刻区間が決まり、その時刻ごとの最小全域森が必要なら、
[IntervalMSF](https://28q.github.io/eezCPLibrary/fast/graph/IntervalMSF.hpp.html) が別にある。

## 実測

`benchmarks/edge_range_connectivity.cpp`、GCC 14、`-O3 -DNDEBUG -mno-avx -mno-avx2`。
同じ CPU に固定した 5 回の中央値、単位は ms。パリティ付き成分数を比較した。
ブロック法は右端を整列してロールバック可能なパリティ DSU で処理し、直接法は区間ごとに DSU を作り直す。
構築と照会はそれぞれ中央値を取っている。

| 辺数・照会数・条件 | 構築 | 最初の照会 | 同じ表で逆順に照会 | 構築＋最初の照会 | ブロック法 | 直接法 |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| 160,000・100,000、広い乱数区間 | 758 | 94.4 | 85.7 | 897 | 1,368 | 未計測 |
| 160,000・260,000、広い乱数区間 | 753 | 192 | 197 | 946 | 2,046 | 未計測 |
| 140,000・70,000、矛盾のないパス上の多重辺 | 57.7 | 23.1 | 24.2 | 80.8 | 311 | 未計測 |
| 160,000・100,000、長さ 0〜7 の区間のみ | 988 | 3.16 | 2.82 | 991 | 15.5 | 8.36 |
| 160,000・8、広い乱数区間 | 1,022 | 0.05 | 0.01 | 1,023 | 12.8 | 6.64 |

照会が少ないか短区間に偏るなら直接法が速い。表を使い回す場合や、
前の答えから次の区間が決まり、照会を事前に並べ替えられない場合に向く。

検索例：区間連結性、辺列、閉路階数、二部性、パリティ制約、edge range connectivity。
