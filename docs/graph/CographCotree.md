---
title: コグラフの判定・非交和と結合の分解木（cotree）
documentation_of: ../../fast/graph/CographCotree.hpp
---

## 問題

単純無向グラフが与えられる。どの 4 頂点を選んでも、その誘導部分グラフが長さ 3 の道 $P_4$ にならないかを判定する。該当するグラフ（カグラフ）は、1 頂点から次の 2 操作だけで構成できる。

- **非交和**：左右の間に辺を張らない。
- **結合**：左の全頂点と右の全頂点の間に辺を張る。

この分解を一度求めると、重みを変えながら最大クリーク・最大独立集合を解いたり、最小色数の彩色を構成したりできる。

## API

- `eez::fast::cograph_cotree(n, edges)`：頂点番号は $0,\ldots,n-1$。辺の順序・端点順は任意。カグラフなら `optional<CographCotree>` に分解木、そうでなければ `nullopt`。失敗時の $P_4$ の頂点は返さない。
- `vertex_count()` は入力頂点数。`root()` と `nodes()`：空グラフの根は −1。葉の番号は元の頂点番号と同じで `left=right=-1`。他のノードは自分より小さい番号の `left,right` を合成する。`join` が真なら結合、偽なら非交和。同種の操作は二分木上で連続してもよく、正規形ではない。
- `maximum_weight_clique(weights)`、`maximum_weight_independent_set(weights)`：頂点ごとの符号付き 64 bit 重みを渡し、`weight`（最大和）と `vertices`（選んだ入力頂点）を得る。空集合を許す。最適値が `INT64_MAX` を超える場合は `overflow_error`。
- `coloring()`：`color_count` と、頂点ごとの 0 始まりの色 `color`。空グラフは 0 色。
- 負の頂点数、自己ループ、重複辺、重み配列の長さ違いは `invalid_argument`。不正な端点は `out_of_range`。内部番号に `int` を使うため $$n>\texttt{INT\_MAX}/2$$ は `length_error`。

~~~cpp
#include "fast/graph/CographCotree.hpp"
#include <cassert>
int main() {
    using E=std::pair<int,int>;
    const E edges[]{ {0,2}, {0,3}, {1,2}, {1,3} };
    const auto tree=eez::fast::cograph_cotree(4,edges);
    assert(tree && tree->nodes().size()==7);
    const std::int64_t weights[]{ 2,5,6,-1 };
    assert(tree->maximum_weight_clique(weights).weight==11);
    assert(tree->maximum_weight_independent_set(weights).weight==7);
    assert(tree->coloring().color_count==2);
}
~~~

## 計算量

頂点数 $N$、辺数 $M$。構築は $O((N+M)\log N)$ 時間、$O(N+M)$ 空間（$N\le1$ は定数時間）。補グラフの辺一覧や隣接行列は作らない。構築後に残す分解木と、各最適化 API の時間・作業領域は $O(N)$。

## 仕組み

LexBFS は、処理済み頂点へのつながり方を辞書順で比較する探索。1 回目を元のグラフ、2 回目を補グラフで行い、2 回目の同順位では 1 回目で早かったものを選ぶ。未処理頂点のグループを分けるとき、元の隣接頂点を右側へ動かせば、補グラフを列挙せずに 2 回目の探索ができる。この 2 つの探索で生じたグループの入れ子から、非交和・結合を交互に組み合わせて木の候補を作る。

作った木は別に検証する。どの頂点対も、それらの最小共通祖先が結合なら辺を持つ。入力全辺でこれを確かめ、さらに結合ノードごとの「左の葉数 × 右の葉数」の総和が $M$ と一致することを確認する。入力辺を全部含み、余分な辺が 1 本もない場合だけ採用する。最小共通祖先には Heavy-Light 分解を使う。

最大重みクリークでは非交和なら片側の良い方、結合なら左右を足す。独立集合ではこの役割が逆。彩色では非交和なら色を再利用し、結合なら左右で別の色を使う。

参考：[Bretscher–Corneil–Habib–Paul, A Simple Linear Time LexBFS Cograph Recognition Algorithm](https://doi.org/10.1137/060664690)。本実装は論文の COTREE 構築と別に、入力辺・辺数の照合を行うため、論文と同じ線形時間は主張しない。

## 実測例

GCC 14.2、`-O3 -DNDEBUG -mno-avx -mno-avx2`、1 コア固定、5 回の中央値。入力辺の生成を除き、同じ辺リストから判定と分解木の構築まで測定した。比較実装は連結成分と補グラフの連結成分による再帰分解で、疎な隣接リスト版と隣接行列版を用意した。

| 入力 | 再帰・隣接リスト | 再帰・隣接行列 | 本実装 |
|---|---:|---:|---:|
| 深い閾値グラフ、800 頂点・16 万辺 | 1,000 ms | 5.62 ms | 7.76 ms |
| 均衡した分解、800 頂点・106,704 辺 | 8.27 ms | 1.41 ms | 12.31 ms |
| 完全グラフ、800 頂点 | 4.53 ms | 1.84 ms | 14.77 ms |
| マッチング、10,000 頂点 | 2.79 ms | 未計測 | 5.83 ms |
| カグラフでない乱択疎グラフ、16,000 頂点 | 7.18 ms | 未計測 | 20.16 ms |

再帰・隣接リスト版は深い分解で同じ辺を何度も調べる。それを抑え、隣接行列を持たずに分解木を構築できる点がこの実装の利点。均衡した分解や、この規模の密グラフでは速い方が別にある。[再現用コード](https://github.com/28q/eezCPLibrary/blob/main/benchmarks/cograph_cotree.cpp)。
