---
title: 少数の直線による点集合の被覆
documentation_of: ../../daily/geometry/PointLineCover.hpp
---

## 問題

整数座標の点列と非負整数 $K$ に対して、全点が高々 $K$ 本の直線のいずれかに乗るか判定する。
乗る場合は覆う直線の一例を求める。

## API

- `eez::daily::point_line_cover(points, k)`：`IntPoint` の列を渡す。解がなければ `nullopt`。
- 結果の各 `PointCoverLine{first, second}` は元の入力の0始まりの番号。番号が異なるときは2点を通る直線、同じときはその点を通る水平線。
- 重複座標を許す。空入力は直線なしで覆える。最小本数や直線順は保証しない。
- 各座標は $[-10^9,10^9]$。範囲外は `invalid_argument`。

~~~cpp
#include "daily/geometry/PointLineCover.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const IntPoint p[]{ {0,0}, {0,1}, {1,1}, {1,-1}, {2,2} };
    assert(!point_line_cover(p, 1));
    const auto cover = point_line_cover(p, 2);
    assert(cover && cover->size() == 2);
}
~~~

## 計算量

残る直線数を $k$ とすると、残りの点のうち異なる $k+1$ 点を選ぶ。
覆えるなら、選んだ点のある2点が同じ直線に乗る。その候補を試し、直線上の全点を除いて再帰する。

入力長 $N$、$K\ge 1$ として、時間 $O(N\log(N+1)+N\binom{K+1}{2}^{K})$、追加空間 $O(N\min(N,K+1))$。
小さい $K$ 用。$K=0$ のときは座標検査と空入力判定のみ。

## 検証問題

- [Codeforces 961D: Pair Of Lines](https://codeforces.com/problemset/problem/961/D)（$K=2$ の判定）
