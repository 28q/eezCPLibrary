---
title: 長方形内の上位 K 点を重み順に列挙
documentation_of: ../../fast/data-structure/RectangleTopKIndex.hpp
---

## 問題

座標と重みを持つ点の列に対し、軸平行の長方形に入る点の上位 $K$ 個を重み順に求める。重みの大きい順と小さい順を選択でき、同じ重みなら元の点番号が小さいものを先に返す。

点はあらかじめ固定し、長方形は問い合わせごとにオンラインで指定する。長方形の境界上にある点も数える。同じ座標・重みの点も、番号が異なれば別の点。

## API

`eez::fast::RectangleTopKIndex` を使う。座標と重みは符号付き64ビットで、負の重みや64ビットの端の値も使える。

| 項目 | 意味 |
| --- | --- |
| `RectangleTopKIndex(points[,preference])` | `Point{x,y,weight}` の列を前処理する。既定は `Preference::largest`。 |
| `Preference::smallest` | 小さい重みから列挙する。どちらでも同点は点番号の昇順。 |
| `Box{xl,xr,yl,yr}` | 閉長方形。幅や高さが0でもよい。端の大小関係が逆なら `std::invalid_argument`。 |
| `count(box)` | 長方形内の点数。 |
| `best(box)` | 上位1点。存在しなければ `std::nullopt`。 |
| `top_k(box,k)` | 最大 $K$ 点を順位順に返す。該当点が $K$ より少なければ、ある点だけ返す。 |
| `top_each(box,k,callback)` | 上位から順に `Hit` を渡す。コールバックが `false` を返した点で停止し、その点も数えた呼び出し回数を返す。 |
| `Hit{index,point}` | 元の点番号（0始まり）とその点。 |

空入力・点が入らない長方形・$K=0$ の列挙は空。同じ座標にある点をまとめないので、同じ重みの点でも順番は一意。

[OfflineRectangleOrderStatistics](https://28q.github.io/eezCPLibrary/fast/data-structure/OfflineRectangleOrderStatistics.hpp.html) は、長方形を先にすべて与えて、重複度込みの第 $K$ 値と和を得る用途向け。本実装は点の **IDと座標を持つ列挙** が必要な場合に使う。重複度をまとめた $K$ 番目や部分和のAPIではない。

## 計算量と仕組み

点数 $N$、異なる $y$ 座標数 $U$、$H=1+\lceil\log_2\max(U,1)\rceil$ とする。以下は $N\ge2$ のときで、点が高々1個なら構築・各問い合わせは定数時間。

- [RangeExtremumIndex](https://28q.github.io/eezCPLibrary/daily/data-structure/RangeExtremumIndex.hpp.html) 1段の時間・領域上界を $S(N)=N+(N/64)\log(1+N/64)$ と置く。前処理 $O(N\log N+HS(N))$、領域 $O(HS(N))$。64要素ごとの疎表の費用を含む。
- `count` と `best` は $O(\log N)$。実際に $$K'$$ 点を列挙すると、時間 $$O(\log N+K'\log(K'+H))$$、作業領域 $$O(H+K')$$。

点を $x$ 順に並べ、 $y$ の波レット行列の各段に、元の点の優先順位に対する静的な区間最小値索引を持つ。問い合わせを互いに重ならない $O(H)$ 個の区間に分ける。各区間の最上位点をヒープに入れ、1点取り出すたびに残りをその点の前後に分ける。各区間の最上位点の中で一番よい点が、まだ出していない全点の中でも一番よい点になる。どちらかの軸で候補が32点以下なら、その軸から直接調べる。

## 使用例

~~~cpp
#include "fast/data-structure/RectangleTopKIndex.hpp"
#include <cassert>
#include <vector>

int main() {
    using Index = eez::fast::RectangleTopKIndex;
    const std::vector<Index::Point> points{ {0,0,7}, {1,1,-2}, {1,1,7}, {3,0,9} };
    const Index index(points);
    const auto hits = index.top_k({0,1,0,1}, 2);
    assert(hits.size() == 2 && hits[0].index == 0 && hits[1].index == 2);
    assert(index.count({0,1,0,1}) == 3);
}
~~~

## 計測

狭い方の座標帯を走査する方式と、必要な各順位を OfflineRectangleOrderStatistics へ一括で渡す方式と比較した。後者は点番号まで一致するように、点番号を含む順位をスコアに使った。前処理込み、GCC `-O3 -mno-avx -mno-avx2`、5回の中央値（ms）。すべての返した点が一致した。

| 入力 | 点数 | 問い合わせ数 | $K$ | 狭い方の座標帯を走査 | この索引 | オフラインで全順位 |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| 広い長方形、1位のみ | 65,000 | 7,800 | 1 | 2,868.77 | 155.18 | 100.21 |
| 広い長方形、上位8点 | 48,000 | 4,200 | 8 | 1,622.27 | 94.65 | 158.07 |
| 狭い長方形 | 65,000 | 18,000 | 5 | 32.97 | 79.58 | 49.47 |
| 問い合わせが少数 | 36,000 | 6 | 3 | 10.14 | 32.68 | 15.47 |
| 上位256点の列挙 | 15,000 | 800 | 256 | 114.13 | 42.15 | 未計測 |

最上位だけをまとめて知る場合は既存のオフライン版が、長方形が細い場合や問い合わせが少数の場合は座標帯の走査が速いことがある。計測用コードは `benchmarks/rectangle_top_k_index.cpp`。

## 参考

- [Navarro・Nekrich・Russo, Space-Efficient Data-Analysis Queries on Grids](https://arxiv.org/abs/1106.4649)
