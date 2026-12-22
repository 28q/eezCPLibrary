---
title: 水平・垂直線分の交差グラフの最大マッチング
documentation_of: ../../fast/geometry/OrthogonalSegmentMatching.hpp
---

## 問題

水平線分の列と垂直線分の列が与えられる。互いに交わる水平線分と垂直線分を対にし、各線分を高々1回使って作れる対の最大数を求める。合わせて、すべての交差対の少なくとも片方を含む、最小個数の線分集合（最小頂点被覆）を返す。

交差には端点での接触も含む。点に退化した線分や、同じ座標の複数の線分も入力できる。同じ向き同士の重なりは辺にならない。

## API

`S = eez::fast::OrthogonalSegmentMatching` とする。

| 項目 | 意味 |
| --- | --- |
| `Horizontal{l,r,y}` | 横座標の閉区間 $[l,r]$ と縦座標 $y$。 |
| `Vertical{x,b,t}` | 横座標 $x$ と縦座標の閉区間 $[b,t]$。 |
| `S::solve(horizontals,verticals)` | 最大マッチングと最小頂点被覆を求める。 |
| `result.size` | マッチングの大きさ。 |
| `result.horizontal_mate / vertical_mate` | 相手側の0始まり番号。組にならなければ `-1`。 |
| `result.horizontal_cover / vertical_cover` | 最小頂点被覆に含まれる各側の線分番号。 |

座標は符号付き64ビット。逆順の線分端点は `std::invalid_argument`。2列を合わせた線分数は `INT_MAX` 未満。番号は元の入力順と対応し、同じ座標でもレコードをまとめない。最小頂点被覆の補集合は、交差辺を持たない最大個数の線分集合になる。

第3引数に `Options{max_explicit_edges,max_oracle_cells}` を指定できる。既定では交差辺を131,072本まで列挙する。超えた場合は途中の辺列を捨てて、辺を列挙しない方式に切り替える。`max_explicit_edges=0` は最初からその方式を使う。内部の探索表には既定で1,200万要素の上限があり、超過時は `std::length_error`。探索表では節点表の欄と登録欄（番兵を含む）を数える。1登録欄は複数の整数を使い、どちらの上限もバイト単位ではない。

## 計算量と仕組み

線分総数を $N$、実際の交差辺数を $X$、列挙の上限を $B$ とする。

以下は線分が $N\ge2$ 本の場合。線分が高々1本なら定数時間・領域。

- **交差が少ない場合**：掃引で交差辺を集め、通常の Hopcroft–Karp 法を使う。時間 $O(N\log N+(N+X)\sqrt N)$、追加領域 $O(N+X)$。
- **交差が多い場合**：辺の列挙を $B$ 本でやめ、交差検索を使う。切り替え後は時間 $O(N^{3/2}\log^2 N)$、追加領域 $O(N\log N)$。列挙の試行は別に $O(N\log N+B)$ 時間・$O(N+B)$ 領域。

列挙しない方法では、水平線分の縦座標を葉にしたセグメント木を使う。垂直線分を縦範囲の分解先に登録し、各表では横座標順に並べる。訪問済みの垂直線分を削除し、削除区間の右端を管理する DSU で未訪問の点まで進む。これにより、水平線分と交わる未訪問の垂直線分が1本あるかを求められる。

この探索を Hopcroft–Karp 法の幅優先探索と、層ごとの増加路検索に使う。最後に増加路が見つからなかったとき、未到達の水平線分と到達した垂直線分が最小頂点被覆になる。交差**の数だけ**が必要な場合は [OrthogonalCrossings](https://28q.github.io/eezCPLibrary/daily/geometry/OrthogonalCrossings.hpp.html) を使える。

## 使用例

~~~cpp
#include "fast/geometry/OrthogonalSegmentMatching.hpp"
#include <cassert>
int main() {
    using S=eez::fast::OrthogonalSegmentMatching;
    std::vector<S::Horizontal> h{ {0,3,1}, {3,3,1} };
    std::vector<S::Vertical> v{ {3,1,1}, {1,0,3} };
    auto r=S::solve(h,v);
    assert(r.size==2 && r.horizontal_mate[1]==0); // 点と端点の接触も対象。
    assert(r.horizontal_cover.size()+r.vertical_cover.size()==2);
}
~~~

## 実測

`benchmarks/orthogonal_segment_matching.cpp` では、掃引で全交差辺を列挙して既存の Hopcroft–Karp 法を使う方法と比較した。GCC 14 `-O3 -mno-avx -mno-avx2`、固定シード、前処理込み、全マッチング数を照合した交互5回の中央値。

| 各向きの線分数・交差辺数 | 全列挙 | 自動選択 | 列挙なしに固定 |
| --- | ---: | ---: | ---: |
| 2,500・約147万 | 38.3 ms | 8.66 ms | 6.93 ms |
| 3,600・約185万 | 58.2 ms | 34.7 ms | 21.3 ms |
| 12,000・102 | 10.1 ms | 9.41 ms | 21.9 ms |
| 5,000・約1.5万 | 5.91 ms | 6.02 ms | 80.9 ms |
| 8,000・約1.6万（長い交互路） | 2.44 ms | 2.71 ms | 9.47 ms |

疎な入力では列挙の方が有利。密だと分かっている場合は、上限を0にして列挙の試行を省ける。
