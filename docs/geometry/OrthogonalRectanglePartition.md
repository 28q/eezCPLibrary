---
title: 穴のない直交多角形の最小長方形分割
documentation_of: ../../fast/geometry/OrthogonalRectanglePartition.hpp
---

## 問題

辺がすべて座標軸に平行な、穴のない単純多角形が与えられる。これを、内部が互いに重ならない軸平行長方形で分割し、**長方形の個数を最小化**する。分割線は元の頂点以外で辺や別の分割線に接してもよい。

重なりを許す被覆、分割線の総延長の最小化、穴を持つ多角形の分割とは別の問題。

## API

`S = eez::fast::OrthogonalRectanglePartition` とする。

- `S::solve(polygon)`：境界を巡回順に並べた `span<const Point>` を渡す。点は `Point{x,y}`（符号付き64ビット整数）。時計回り・反時計回りのどちらでもよく、同方向に並ぶ同一直線上の中間点は取り除く。最後に始点を繰り返さない。
- 結果は `vector<Rectangle>`。各 `Rectangle{l,b,r,t}` は幅・高さが正の閉長方形。内部は重ならず、和集合は元の多角形になる。個数は `result.size()`。
- 不正な境界（非軸平行、長さ0の辺、引き返し、自己交差・自己接触）は `std::invalid_argument`。頂点数が実装上限 `INT_MAX/8` 以上なら `std::length_error`。
- `S::solve(polygon, options)` では `Options::max_direct_ray_pairs` と `Options::matching` を調整できる。前者は直線探索を直接比較で行う際の積の上限、後者は [OrthogonalSegmentMatching](https://28q.github.io/eezCPLibrary/fast/geometry/OrthogonalSegmentMatching.hpp.html) の探索予算。予算の違いで最小個数は変わらないが、同数の別の分割を返す場合がある。

## 仕組み

内角270度の頂点を凹頂点とする。多角形内部を通って凹頂点同士を結ぶ水平・垂直の線分を集める。水平線分同士・垂直線分同士は内部で交わらないので、両方の向きの交差・端点接触だけを辺とする二部グラフを作れる。

最小頂点被覆の補集合を取り、互いに交わらない線分をできるだけ多く採用する。残った凹頂点からは、多角形の境界か既に採用した垂直線分まで、内向きの水平線分を引く。こうしてできた面の境界をたどり、長方形を出力する。

凹頂点数を $R$、互いに交わらない凹頂点間線分の最大個数を $D$ とすると、最小の分割数は $R+1-D$。[Liou・Tan・Lee の単純直交多角形の最小分割](https://ir.lib.nycu.edu.tw/server/api/core/bitstreams/fa99356d-1701-4965-ae44-4199238328c8/content)および [Ferrari・Sankar・Sklansky の独立集合への帰着](https://www.sciencedirect.com/science/article/pii/0734189X84901397)を参照。

## 計算量

頂点数 $N$ に対して、線分の発見・自己交差の検査・面の復元は各 $O(N\log N)$。交差グラフのマッチングを含めると時間 $O(N^{3/2}\log^2(N+1))$、領域 $O(N\log(N+1))$。これは既定の上限で辺の列挙を抑えた場合の上界。交差が少なければ、辺を列挙する方式により速く処理できる。

## 使用例

~~~cpp
#include "fast/geometry/OrthogonalRectanglePartition.hpp"
#include <cassert>
int main() {
    using S=eez::fast::OrthogonalRectanglePartition;
    std::vector<S::Point> l_shape{ {0,0}, {4,0}, {4,2}, {2,2}, {2,4}, {0,4} };
    auto parts=S::solve(l_shape);
    assert(parts.size()==2);
}
~~~

## 実測

`benchmarks/orthogonal_rectangle_partition.cpp` で、直線探索を直接比較し、交差を全列挙する方式と比較した。境界の検査・面の復元は同じ実装を使う。GCC 14 `-O3 -mno-avx -mno-avx2`、全工程込み、交互5回の中央値。

| 多角形 | 直接比較＋交差列挙 | 自動選択 |
| --- | ---: | ---: |
| 204頂点・片側の切り欠き | 0.141 ms | 0.144 ms |
| 4,004頂点・片側の切り欠き | 10.1 ms | 3.87 ms |
| 12,004頂点・対向する切り欠き | 106 ms | 21.9 ms |
| 12,804頂点・四方の切り欠き | 221 ms | 34.8 ms |

204頂点で直線探索を掃引、マッチングを辺の列挙なしに固定すると0.176 ms。小さい入力では直接比較のほうが有利なことがある。
