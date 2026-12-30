---
title: 重み和が K 以上の点を含む軸平行長方形の最小面積・周長
documentation_of: ../../fast/geometry/MinimumWeightedEnclosingRectangle.hpp
---

## 問題

座標と非負重みが付いた点の列に対し、含まれる点の重みの合計が $K$ 以上となる、面積または周長が最小の軸平行長方形を求める。点の大部分を含め、小さい重み分だけを外に出せる場合に向く。

長方形は閉領域で、幅や高さが0でもよい。重み1を指定すると、点を少なくとも $K$ 個含む長方形を求める。同じ座標にある点の重みはすべて数える。

## API

| 項目 | 意味 |
| --- | --- |
| `eez::fast::EnclosingRectanglePoint{x,y,weight}` | 符号付き64ビット座標と、非負の64ビット重み。既定の重みは1。 |
| `minimum_weighted_enclosing_rectangle(points,K,objective,work_budget)` | 最適な長方形を1つ返す。合計重みが $K$ 未満なら `std::nullopt`。 |
| `EnclosingRectangleObjective::area / perimeter` | 面積・周長のうち最小にする量。既定は面積。 |
| `result.xl,yl,xr,yr` | 長方形の4端点。 |
| `result.objective` | 最適値。符号なし128ビット。 |
| `result.covered_weight` | 返した長方形が実際に含む重み。 |

入力重みの合計は `UINT64_MAX` 以下。超える場合は `std::overflow_error`。$K=0$ なら原点だけの長方形を返す。最適解が複数ある場合の端点の辞書順は保証しない。

`work_budget` は「調べる軸方向の候補帯の数 ×（残した点の数 + 1）」の上限で、既定は6,000万。上限を超えたときは `std::length_error` を送出し、近似値は返さない。

## 計算量と仕組み

入力点数を $N$、外に出せる重みを $H$、候補として残す正重みの点数を $F$ とする。左右または上下のどれかに端から順に除いたとき、累積重みが $H$ を超えない範囲の点だけを残す。端と同じ座標の点はまとめて扱う。残らなかった点はどの実行可能解にも含まれるため、その合計重みと包囲長方形だけを保持すればよい。四辺とも動かせないと分かる場合は、整列せずに包囲長方形を返す。

候補の横帯を試し、帯の内側にある点を縦座標順に見て、二本のポインタで必要重みを満たす最小の縦幅を求める。必須点の包囲長方形は常に含める。横・縦を入れ替えた方が候補帯が少ない場合は、縦帯を試す。

時間は $N\ge2$ で $O(N\log N+F^3)$（点が高々1つなら定数）、追加領域は $O(N)$。正重みは整数なので $F \le \min(N,4H)$ だが、同一座標の点がまとまる場合や個々の重みが大きい場合はさらに小さくなる。除外できる重みが大きい一般入力で準二乗時間を保証するものではない。

## 使用例

~~~cpp
#include "fast/geometry/MinimumWeightedEnclosingRectangle.hpp"
#include <cassert>
#include <vector>
int main() {
    using P = eez::fast::EnclosingRectanglePoint;
    const std::vector<P> points{ {0,0,3}, {3,4,3}, {100,200,1} };
    const auto r = eez::fast::minimum_weighted_enclosing_rectangle(points, 6);
    assert(r && r->objective == 12 && r->covered_weight == 6);
}
~~~

## 実測

`benchmarks/minimum_weighted_enclosing_rectangle.cpp` では、横の候補帯だけを除外可能重みで絞り、各帯で縦方向に全点を調べる方法と比較した。四辺が動かせないケースは両方式で直接返す。GCC 14、`-O3 -mno-avx -mno-avx2`、前処理込みの交互5回の中央値。全て最適値を照合した。

| 点数・条件 | 横方向だけで絞る | 四辺で絞る |
| --- | ---: | ---: |
| 50,000点、単位重み、除外できる重み24 | 119.86 ms | 10.93 ms |
| 16,000点、単位重み、除外できる重み55 | 176.38 ms | 5.47 ms |
| 65,000点、同一座標が多く四辺固定 | 0.33 ms | 0.41 ms |
| 150点、除外できる重み145（周長） | 4.45 ms | 5.90 ms |

除外できる点が少ない場合に効果が大きい。小さい入力で外に出せる点が多い場合は、この絞り込みの方が遅くなることがある。

## 参考文献

- [Chan–Har-Peled, Smallest $k$-Enclosing Rectangle Revisited (2019), §2.2](https://arxiv.org/abs/1903.06785)。点数が基準の場合に、除外できる点数が少なければ四辺の端の点だけを残す還元が示されている。ここでは座標が等しい点のグループと重みを扱い、残った点を二本のポインタで探索する。
