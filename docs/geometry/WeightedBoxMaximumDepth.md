---
title: 3次元軸平行直方体の被覆重み和の最大値
documentation_of: ../../fast/geometry/WeightedBoxMaximumDepth.hpp
---

## 問題

符号付きの重み $w_i$ を持つ3次元の軸平行な箱
$B_i=[l_{ix},r_{ix})\times[l_{iy},r_{iy})\times[l_{iz},r_{iz})$ が与えられる。
点 $p$ を含む箱の重みの和 $\sum_{i:p\in B_i} w_i$ の最大値と、
その値を取る点を一つ求める。

領域外の点も選べる。負の箱しかない場合などは、実在する領域外の点で重み0を返す。
箱は**半開**なので、隣り合う箱の接触面は両方には含まれない。

## API

| API | 内容 |
| --- | --- |
| `Box{lower, upper, weight}` | 符号付き64ビットの3座標を2組、符号付き64ビットの重みを1個。 |
| `solve(boxes)` | `Result{value, point}`。値は符号付き128ビット、点は整数座標。 |
| `solve(boxes, {backend, slab_block})` | `Automatic`, `ActiveSections`, `Slabs`。ブロック指定0で自動。 |

上下限が逆転する入力はエラー。空の箱や重み0の箱は無視する。
箱の個数は $2^{24}$ 以下。これは添字上限であり、実行時間・メモリが実用的である保証ではない。
整数座標の箱では値が変わる各セルの左端も整数なので、実数上の最大値と一致する。
閉区間や、有界な探索範囲の内部だけでの最大値には対応しない。

~~~cpp
#include <cassert>
#include <vector>
#include "fast/geometry/WeightedBoxMaximumDepth.hpp"

int main() {
    using S = eez::fast::WeightedBoxMaximumDepth;
    const std::vector<S::Box> boxes{
        { {0,0,0}, {4,4,4}, 6},
        { {2,2,2}, {5,5,5}, 5},
        { {2,2,2}, {3,3,3}, -9}
    };
    const auto ans = S::solve(boxes);
    assert(ans.value == 11);
    assert(ans.point[0] >= 2 && ans.point[0] < 4);
}
~~~

## 計算量

入力を $M$ 個、うち非空かつ非ゼロの箱を $N$ 個とする。最初の入力検査に $O(M)$ 時間がかかる。以下は検査後の計算量で、$N\le1$ なら時間・領域とも定数。
`Slabs` は幅方向の内部端点数を $B$ 以下にした断面帯に分割する。
箱数 $N\ge2$ で時間 $O((N^2/B+NB)\log N)$、領域 $O(N)$。
既定の $B\approx\sqrt{N}$ で $O(N^{3/2}\log N)$ 時間。

断面帯全体を覆う箱は $x$ に依存しない。断面帯を部分的に覆う短い箱だけ
$y$ ごとに $x$ 方向の最大値を計算すれば、残りは全幅の箱の寄与との和の最大化になる。
外側の掃引で座標が同じ開始・終了イベントはまとめて処理する。

`ActiveSections` は活動中の箱だけで平面掃引をやり直す。
断面に現れる箱の延べ数を $I$ として、$N\ge2$ で $O((N+I)\log N)$ 時間、領域 $O(N)$。
自動では延べ数と断面帯の処理量の見積もりを比較する。
3次元の完全動的な最大重なりを扱う実装ではない。

考え方の参考: [Suri・Xue・Yang・Zhu, SoCG 2025, Lemma 7](https://doi.org/10.4230/LIPIcs.SoCG.2025.77)。

## 実測と使い分け

GCC C++20、前処理・最大点の復元込みの3回中央値。
広く重なる箱2,300個では、活動断面法 3,194 ms → 自動 196 ms。
一方、狭い座標に重なりが偏る箱2,000個では、強制断面帯法 38.2 ms に対して自動 8.78 ms。
1層に揃った箱では断面帯法の 3.47 ms に対して自動 4.76 ms で、選択は実測最速を保証しない。
