---
title: 三角形分割を使う単純多角形内の最短経路
documentation_of: ../../fast/geometry/TriangulatedPolygonPath.hpp
---

## 問題

穴のない単純多角形、その三角形分割、始点 $s$ と終点 $t$ が与えられる。多角形の内部または境界だけを通る最短経路を求める。たとえば折れ曲がった通路では、壁を突っ切らずに各曲がり角を回り込む最短経路が得られる。

## 入力の条件

- 多角形は**単純・穴なし**。頂点を境界順（時計回り・反時計回りどちらでも可）に渡す。終端に始点を重ねない。隣接 3 頂点が一直線でも、分割内の各三角形の面積が正ならよい。
- 辺や頂点を共有してよいが、内部が重ならない正しい三角形分割を**呼び出し側が用意する**。各三角形は境界頂点 3 個の 0 始まり番号。三角形の順番や向きは任意。補助頂点・穴・自己交差は非対応。
- 頂点と問い合わせ点は `eez::daily::IntPoint`。座標の絶対値は $10^9$ 以下。この範囲では向きと線分上の判定に整数演算を使う。経路の頂点は整数だが、ユークリッド長は `long double` の近似値。
- 入力時に点の重複、退化した三角形、辺の共有数、向き、双対木の接続性などを検査する。**辺の交差や三角形の幾何学的な重なりをすべて検査する機能ではない。**

## API

- `eez::fast::TriangulatedPolygonPath g(vertices, triangles)`：分割から索引を構築。
- `locate_triangle(p)`：点を含む三角形の入力番号（`optional<size_t>`）。共有辺や頂点上なら、含む三角形のうち最初のもの。外部の点なら `nullopt`。
- `shortest_path(s,t)`：`optional<eez::daily::PolygonVisibilityPath>`。始点か終点が外部なら `nullopt`。`points` は両端を含む経路、`length` はその長さ。
- `shortest_path(s,t,source_triangle,target_triangle)`：含まれる三角形が既知なら、点位置探索を省いて `PolygonVisibilityPath` を返す。共有辺・頂点上では、その点を実際に含む三角形ならどれでも指定できる。
- 範囲外の番号・座標は `out_of_range`。検出できた分割の不整合や「点が指定三角形に含まれない」は `invalid_argument`。

~~~cpp
#include "fast/geometry/TriangulatedPolygonPath.hpp"
#include "daily/geometry/PolygonTriangulation.hpp"
#include <cassert>
int main() {
    using eez::daily::IntPoint;
    using eez::fast::TriangulatedPolygonPath;
    const IntPoint p[]{ {0,0}, {6,0}, {6,2}, {2,2}, {2,6}, {0,6} };
    auto tri=eez::daily::triangulate_simple_polygon(p);
    TriangulatedPolygonPath g(p,tri);
    const auto route=g.shortest_path({5,1},{1,5});
    assert(route && route->points.size()==3);
    assert((route->points[1]==IntPoint{2,2}));
    assert(!g.shortest_path({5,1},{5,5}));
}
~~~

## 計算量

頂点数 $N$、始終点を含む三角形間の双対木上の辺数 $K$ とする。

| 操作 | 計算量 |
|---|---|
| 渡された分割から構築 | $O(N\log N)$ 時間、$O(N)$ 空間 |
| 点の位置探索・番号なしの問い合わせ | $O(N)$ 時間 |
| 三角形番号付きの問い合わせ | $O(K+1)$ 時間・作業領域（経路の出力を含む） |

例の耳切り法は別途 $O(N^2)$ 時間。分割がなく 1 回しか問い合わせない場合は、この費用も比較に含める。穴のある多角形や一般の可視グラフを置き換える実装ではない。

## 仕組み

各三角形を頂点、共有対角線を辺とすると、単純多角形の双対グラフは木になる。始点から終点に向かう経路は、この木の 1 本の道に並ぶ共有辺を順に通れる。途中で道から外れた枝に寄っても、同じ共有辺に戻る必要がある。その寄り道は共有辺上の線分に置き換えて短くできる。

共有辺を順に処理し、現在の先端から次に通れる範囲を左右の凸な鎖として両端キューに保つ。次の共有辺の端点を加えるとき、不要になった折れ点を取り除く。鎖を締める操作が先端を越えたら、その曲がり角は最短経路に確定する。キューを先頭まで巻き戻して再計算せず、各端点を挿入・削除する回数が定数なので、共有辺数に比例する。

参考：[Hershberger–Snoeyink, Computing Minimum Length Paths of a Given Homotopy Class](https://ics-archive.science.uu.nl/research/techreps/repo/CS-1990/1990-37.pdf#page=11)、[Lee–Preparata, Euclidean Shortest Paths in the Presence of Rectilinear Barriers](https://doi.org/10.1002/net.3230140304)。

## 実測例

GCC 14.2、`-O3 -DNDEBUG -mno-avx -mno-avx2`、1 コア固定、5 回交互の中央値。[既存の可視グラフ版](https://28q.github.io/eezCPLibrary/daily/geometry/PolygonVisibilityPath.hpp.html) と、1 組の経路を求める合計時間を比較した。右の 2 列はいずれも索引構築を含み、最後の列は耳切り法の時間も含む。

| 入力 | 可視グラフ版 | 分割を提供 | 耳切り法込み |
|---|---:|---:|---:|
| 320 頂点、ジグザグの通路 | 57.0 ms | 0.067 ms | 1.04 ms |
| 320 頂点、高さが不均一なジグザグ | 36.4 ms | 0.077 ms | 0.978 ms |
| 320 頂点、直線で通れる通路 | 3.30 ms | 0.060 ms | 0.825 ms |

最後の通路では、その形状に特化して直線が通れるかだけを調べると約 0.25 µs だった。直線で届くと事前に分かっていれば索引は不要。[再現用コード](https://github.com/28q/eezCPLibrary/blob/main/benchmarks/triangulated_polygon_path.cpp)。
