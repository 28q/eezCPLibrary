---
title: 凸多角形の指定面積比に最も近い対角線
documentation_of: ../../daily/geometry/ConvexAreaChord.hpp
---

## 問題

凸多角形の頂点列と比率 $p/q$ に対して、隣り合わない頂点を結ぶ線分で多角形を2つに分ける。
片方の面積が多角形全体の面積の $p/q$ 倍に最も近くなる対角線と、その側を求める。

## API

- `eez::daily::closest_convex_area_chord(polygon,p,q)`：周回順の `IntPoint` 列、$0\le p\le q$、$q>0$ の `uint32_t` を渡す。
- 返値の `first,last` は0始まりの番号。入力順に `first` から `last` まで進む側を選ぶ。必要なら末尾から先頭へ回る。入力を逆向きに並べると「進む側」も反転するため、返値は渡した順序で解釈する。
- `area_twice` と `polygon_area_twice` は選んだ側と全体の面積の2倍。目標との差の2倍は `error_whole + error_numerator / error_denominator` の有理数として返す。`error_denominator=q`、$$0\le\mathrm{error\_numerator}<q$$ で、分数部分は既約とは限らない。
  目標が0または全面積でも、面積0の側は候補に含まれない。同値の選び方は未規定。
- 時計回りと反時計回りに対応し、一直線上の連続頂点を許す。凸・周回順・頂点重複なしは前提で、検査しない。両側が正の面積になる対角線がなければ `nullopt`。
- 各座標は $[-10^9,10^9]$。比率または座標が範囲外なら `invalid_argument`。

~~~cpp
#include "daily/geometry/ConvexAreaChord.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const IntPoint p[]{ {0,0}, {4,0}, {4,4}, {0,4} };
    const auto v = closest_convex_area_chord(p,1,3);
    assert(v && v->area_twice == 16 && v->polygon_area_twice == 32);
    assert(v->error_whole == 5 && v->error_numerator == 1 && v->error_denominator == 3);
}
~~~

## 計算量

片側の面積が目標以上になる最初の終点と、その直前を調べる。
凸性により終点を進めると面積は非減少、始点を進めると非増加なので、2つの添字を一周ずつ進められる。

頂点数 $N$ に対して時間 $O(N)$、追加空間 $O(1)$。

## 検証問題

- [AtCoder ABC250 F: One Fourth](https://atcoder.jp/contests/abc250/tasks/abc250_f)
