---
title: 点列の区間で内積の最大・最小を求める
documentation_of: ../../fast/geometry/SubarrayLinearSupport.hpp
---

## 問題

2次元の点列 $P_0,\ldots,P_{N-1}$、半開区間 $[l,r)$、方向ベクトル $d$ に対し、

$$
\min_{l\le i<r} P_i\cdot d,\qquad
\max_{l\le i<r} P_i\cdot d
$$

と、それぞれを達成する点の番号を求める。点列は座標順でなくてもよく、同じ点が複数回現れてもよい。点を結ぶ折れ線が自己交差しないといった条件もない。

位置や時刻で点を並べたとき、指定区間の点がある直線のどちら側にあるか、ある方向にどれだけ広がっているかを調べるのに使える。

## API

`eez::fast::SubarrayLinearSupport` を使う。`Point{x,y}` は符号付き64ビット座標を持つ。

| 項目 | 意味 |
| --- | --- |
| `SubarrayLinearSupport(points[,policy[,direct_threshold]])` | 点列を前処理する。変更はできない。 |
| `maximum(l,r,d)` / `minimum(l,r,d)` | 内積の最大値または最小値と、その点を返す。 |
| `width(l,r,d)` | 両方の結果を `low` と `high` に持つ。幅 `value()` は最大値と最小値の差。 |
| `Witness{value,index,point}` | 内積の値（符号付き128ビット）、点の0始まりの番号、座標。 |
| `Catalogs::cascaded` | 一度の二分探索から、同じ方向を子の凸包に伝える。既定。 |
| `Catalogs::binary_search` | 各凸包を個別に二分探索する。補助情報が少なく、前処理が軽い。 |
| `direct_threshold` | 長さがこの値以下の区間は全探索する。既定は12。 |

最大値・最小値が同じ点は、元の点列で最初のものを選ぶ。ゼロ方向では $l$ を返す。空区間は `std::nullopt`。不正な区間は `std::out_of_range`。

前処理する点座標の絶対値は `coordinate_limit = (1LL << 30) - 1` 以下。方向ベクトルの成分は符号付き64ビットの全範囲を使える。内積と方向の比較は128ビット整数で厳密に計算する。幅は方向ベクトルの長さで割っていないため、単位を揃える場合は呼び出し側で正規化する。

## 計算量と仕組み

点数 $N\ge2$ で、前処理・領域は両方式とも $O(N\log N)$。既定の問い合わせは $O(\log N)$、`binary_search` は $O(\log^2 N)$。点が高々1個では前処理・照会は定数時間。全探索を選ぶ長さの上限を任意に大きくした場合は、その経路に $O(r-l)$ かかる。

区間をセグメント木の節点に分解し、各節点の凸包で内積を最大にする頂点を選ぶ。凸包の各辺の外向き法線だけが、最大値を取る頂点の切り替わる方向になる。辺の法線と一致する場合は、その辺上の元の点の最小番号を保存して使う。

高速版は、各節点で自身の法線リストに子のリストの2要素おきのサンプルを合流しておく。根で方向を二分探索した後は、親の順位から子の順位を定数時間で求められる。角度を整数で粗く分類するが、分類が一致した場合は外積の比較で決着させるため、丸めで順位や同点判定が変わらない。

## 使用例

~~~cpp
#include "fast/geometry/SubarrayLinearSupport.hpp"
#include <cassert>
#include <vector>

int main() {
    using Index = eez::fast::SubarrayLinearSupport;
    const std::vector<Index::Point> points{ {10,10}, {2,0}, {1,3}, {3,1} };
    const Index idx(points);
    const auto q = idx.width(1,4,{1,2});
    assert(q && q->low.index == 1 && q->high.index == 2);
    assert(q->low.value == 2 && q->high.value == 7 && q->value() == 5);
}
~~~

## 計測

同じ点列・問い合わせで答えと点番号が一致することを確認した。点数は32,768。C++20、GCC `-O3 -mno-avx -mno-avx2`、5回の中央値（ms）。時間は前処理と問い合わせの合計。

| 入力・区間 | 問い合わせ数 | 全探索 | 個別に二分探索 | カスケード |
| --- | ---: | ---: | ---: | ---: |
| 凸位置にある点・広い区間 | 17,000 | 466.53 | 71.57 | 90.91 |
| ランダムな点・広い区間 | 17,000 | 459.07 | 46.89 | 48.98 |
| 長さ1〜12 | 100,000 | 6.31 | 35.28 | 54.56 |
| 問い合わせが少数 | 24 | 0.64 | 22.86 | 38.90 |
| 凸位置にある点・ほぼ配列全体 | 17,000 | 1,165.51 | 82.78 | 78.90 |

最後の行は問い合わせだけなら、個別に二分探索する方式の50.78 msに対して36.95 ms。カスケードは前処理が重く、短い区間や問い合わせが少ない場合は索引を作らず全探索する方が速い。計測用コードは `benchmarks/subarray_linear_support.cpp`。

## 参考

- [Chazelle・Guibas, Fractional Cascading: II. Applications](https://www.cs.princeton.edu/~chazelle/pubs/FractionalCascading2.pdf)（凸包木の方向探索）
- [Wang, Algorithms for Subpath Convex Hull Queries and Ray-Shooting Among Segments](https://drops.dagstuhl.de/entities/document/10.4230/LIPIcs.SoCG.2020.69)（関連する単純な折れ線の部分パス凸包探索。本実装は点列から内積の極値だけを求める方式）
