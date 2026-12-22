---
title: 色が異なる点の最近対と、指定集合をまたぐ最近対
documentation_of: ../../fast/geometry/EuclideanColorSeparation.hpp
---

## 問題

平面上の固定された点列と点ごとの色が与えられる。点を1つ指定して色を変更しながら、色が異なる2点でユークリッド距離が最小の組を求める。

また、点番号の集合 $S$ が与えられたとき、片方が $S$、もう片方が補集合に属する最近対も求められる。この問い合わせは現在の色を使わず、変更もしない。いずれも、距離の二乗が最小の組が複数なら、点番号を昇順に並べた組が辞書順で最小のものを返す。

## API

`eez::fast::EuclideanColorSeparation` を使う。点番号は0始まり。

| 項目 | 意味 |
| --- | --- |
| `EuclideanColorSeparation(points[,colors])` | 固定点列を前処理する。色を省略すると全点の色は0。非空の色配列を渡す場合は点数と一致させる。 |
| `recolor(i,color)` | 点 $i$ の色を変更する。色は符号付き64ビット。 |
| `closest_different()` | 異なる色の最近対。条件を満たす組がなければ `std::nullopt`。 |
| `closest_cut(subset)` | 指定された点番号の集合と補集合をまたぐ最近対。重複した点番号は1回として扱う。どちらかが空なら `std::nullopt`。 |
| `Pair{ squared,first,second }` | 距離の二乗（符号付き64ビット）と、昇順の点番号。 |

各座標は $[-10^9,10^9]$ の整数。同じ座標の点も、点番号が異なれば別の点。近い点から順に列挙したり、任意の2色だけを指定して他の色を無視したりするAPIではない。

## 計算量と仕組み

以下は点数 $N\ge2$ の場合。`closest_cut` に渡す点番号の個数を $K$ とする。前処理 $O(N\log N)$、領域 $O(N)$、色変更 $O(\log N)$、色違いの最近対 $O(1)$、指定集合の最近対 $O(K)$。$N\le1$ では前処理と1点の色変更は定数時間。

- **座標が異なる場合**：任意のカットで最短の辺の直径円には、端点以外の点が境界を含めて存在しない。存在すると、その点からカットの反対側の端点までの辺のほうが短い。したがって同じ最短距離の辺もすべて Delaunay グラフに含まれる。辺を「距離の二乗、端点番号」の順に扱う Euclidean MST には、各カットで最初の辺が入る。
- **色変更**：座標をまとめた MST では頂点の次数が高々6。ある点に接続する2辺の角度が $60^\circ$ 未満なら、2辺の反対側の端点を直接結ぶ辺が長い方より短く、長い方を交換できるため。色変更時はその座標に接する辺と、座標内にある距離0の候補だけ更新する。
- **同じ座標・指定集合**：座標内に両側の点があると距離0になり、両側の最小点番号から辞書順最小の組が求まる。どの座標も両側にまたがらなければ、集合に含まれる座標に接する MST 辺だけ見ればよい。

## 使用例

~~~cpp
#include "fast/geometry/EuclideanColorSeparation.hpp"
#include <cassert>
#include <vector>

int main() {
    using Index = eez::fast::EuclideanColorSeparation;
    const std::vector<Index::Point> points{ {0,0}, {0,0}, {2,0}, {4,0} };
    const std::vector<Index::Color> colors{ 0, 0, 1, 1 };
    Index index(points, colors);
    assert(index.closest_different() == (Index::Pair{4,0,2}));
    index.recolor(1, 5);
    assert(index.closest_different() == (Index::Pair{0,0,1}));
    const std::vector<int> s{0,1};
    assert(index.closest_cut(s) == (Index::Pair{4,0,2}));
}
~~~

## 計測

同じ Euclidean MST を距離順に見て、最初に条件を満たす辺で打ち切る方式と比較した。GCC `-O3 -mno-avx -mno-avx2`、5回の前処理込みの中央値（ms）。答えはすべて点番号まで一致した。

| 入力 | $N$ | 変更・問い合わせ数 | 距離順に探索 | このライブラリ |
| --- | ---: | ---: | ---: | ---: |
| 離れた点群＋点群の外で色を変更 | 33,000 | 9,000 | 383.50 | 51.15 |
| ランダムな色分け・色変更 | 25,000 | 18,000 | 36.90 | 37.45 |
| 全点が同じ座標、後ろの点番号を色変更 | 35,000 | 10,000 | 276.44 | 14.32 |
| 色変更が少数 | 36,000 | 4 | 51.26 | 52.70 |
| 毎回16個の点番号で指定集合を作る | 22,000 | 6,000 | 44.68 | 37.16 |

距離順の先頭付近に色違いの辺があり続ける場合は、探索方式の方が速いことがある。特に前処理後の色変更・問い合わせが少数しかなければ差は出にくい。計測用コードは `benchmarks/euclidean_color_separation.cpp`。

## 参考

- [Dumitrescu・Guha, Extreme Distances in Multicolored Point Sets](https://www.jgaa.info/index.php/jgaa/article/view/paper80)
- [Shamos・Hoey, Closest-Point Problems](https://euro.ecom.cmu.edu/people/faculty/mshamos/1975ClosestPoint.pdf)
