---
title: カクタスグラフの高々2頂点削除後の連結性・成分サイズ
documentation_of: ../../fast/graph/CactusVertexFailureIndex.hpp
---

## 問題

無向カクタスグラフが与えられる。各問い合わせで高々 2 頂点を取り除き、
残ったグラフの成分数、指定した 2 頂点が属する成分の大きさと連結性を求める。
削除は各問い合わせにだけ適用され、次の問い合わせには引き継がない。

2 頂点が同じ閉路上なら、削除後に閉路の両側が分離することがある。
木、非連結グラフ、孤立点も扱う。

## API

`#include "fast/graph/CactusVertexFailureIndex.hpp"`、名前空間は `eez::fast`。頂点は $0$ 始まり。

- `CactusVertexFailureIndex(n, edges)`：
  各二重連結成分が橋または単純な閉路であるグラフを構築する。
  平行辺 2 本は長さ 2 の閉路とみなす。自己ループ、平行辺 3 本以上、弦のある閉路などは受け付けない。
- `query(u,v,a,b)`：頂点 $a,b$ を削除し、`{connected,components,size_u,size_v}` を返す。
- `components_after(a,b)`、`component_size_after(u,a,b)` は個別の値を返す。
  `a,b` はそれぞれ省略または `nullopt` で削除なし。同じ頂点を指定したら 1 回だけ削除する。
- 削除された照会頂点の成分サイズは 0。削除された頂点自身とは連結でない。

範囲外の頂点は `out_of_range`、カクタスの条件を満たさない場合や負の頂点数は `invalid_argument`。
補助木の頂点数が内部の整数範囲を超えた場合は `length_error`。
構築後は元の辺列を借用しない。

~~~cpp
#include "fast/graph/CactusVertexFailureIndex.hpp"
#include <cassert>
#include <utility>

int main() {
    const std::pair<int,int> edges[]{ {0,1}, {1,2}, {2,3}, {3,0}, {0,4}, {2,5} };
    const eez::fast::CactusVertexFailureIndex index(6,edges);
    const auto a=index.query(1,3,0);
    assert(a.connected && a.components==2 && a.size_u==4);
    const auto b=index.query(1,3,0,2);
    assert(!b.connected && b.components==4 && b.size_u==1 && b.size_v==1);
    assert(index.component_size_after(0,0,2)==0);
}
~~~

## 仕組み

ブロックカット木で、照会頂点から見た削除頂点の向こう側を取り除く。
2 つの除去範囲は互いに素か、一方が他方を含むため、部分木サイズでその合併を数えられる。

ただし、削除頂点が同じ閉路にある場合だけ、ブロックカット木では表せない分断が起きる。
元の閉路を 2 本の開いた弧に分け、各閉路頂点から外につながる枝のサイズを累積和で数える。
照会頂点から閉路への入口が削除された頂点なら、その照会頂点は既に閉路から切り離されており、
弧による補正は不要。そうでなければ、入口が属する弧の頂点数を返す。

壊れていない閉路の個数を $$C'$$ とすると、成分数は $$\lvert V'\rvert-\lvert E'\rvert+C'$$。
削除頂点同士を結ぶ辺と、2 頂点が共有する閉路を二重に引かないよう補正する。

## 計算量

頂点数 $N$、辺数 $M$。Union-Find とブロックカット木、重軽分解で
構築 $O((N+M)\alpha(N))$、領域 $O(N+M)$、各照会 $O(\log N)$。
$\alpha$ は逆 Ackermann 関数。頂点 1 個だけの削除後の連結性なら、
一般の無向グラフにも使える
[BlockCutForest](https://28q.github.io/eezCPLibrary/daily/graph/BlockCutForest.hpp.html) が別にある。

## 実測

`benchmarks/cactus_vertex_failures.cpp`、GCC 14、`-O3 -DNDEBUG -mno-avx -mno-avx2`。
同じ CPU に固定した 3 回の中央値（ms）。比較先は、削除頂点に接する辺を列挙して
[BatchEdgeFailureConnectivity](https://28q.github.io/eezCPLibrary/daily/graph/BatchEdgeFailureConnectivity.hpp.html)
に一括で渡す方法。削除頂点として残る孤立点を除外し、同じ答えを返すことを確認した。

| 頂点数・照会数・条件 | 構築 | 照会 | 合計 | 辺削除に変換 | 照会ごとの BFS |
| --- | ---: | ---: | ---: | ---: | ---: |
| 85,000・60,000、閉路をつないだグラフ | 56.33 | 17.92 | 75.63 | 522 | 未計測 |
| 26,000・6,400、高次数の頂点を繰り返し削除 | 7.89 | 0.82 | 8.67 | 811 | 未計測 |
| 85,000・8、閉路をつないだグラフ | 30.03 | 0.01 | 30.04 | 8.12 | 12.93 |

問い合わせが少なければ前処理の分だけ遅い場合がある。
構築後は問い合わせをまとめて用意する必要がなく、高次数の削除でも入射辺を列挙しない。

検索例：カクタス、二頂点削除、成分数、閉路上の分断、vertex failure connectivity。
