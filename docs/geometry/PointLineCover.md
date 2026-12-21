---
title: 少数の直線による点集合の被覆
documentation_of: ../../daily/geometry/PointLineCover.hpp
---

## 問題

整数座標の点列と非負整数 $K$ に対して、全点が高々 $K$ 本の直線のいずれかに乗るか判定する。
乗る場合は覆う直線の一例を求める。

## API

- `eez::daily::point_line_cover(points, k)`：`std::span<const IntPoint>` の列を渡す。結果は `std::optional<std::vector<PointCoverLine>>` で、覆えなければ `std::nullopt`。
- 結果の各 `PointCoverLine{first, second}` は元の入力の0始まりの番号。番号が異なるときは2点を通る直線、同じときはその点を通る水平線。
- 重複座標を許し、同一座標の代表は最小の入力番号。空入力は空の直線列。最小本数、直線順、返す直線同士が異なることは保証しない。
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

入力長 $N\ge1$、$K\ge1$ の場合、時間 $O(N(\log N+\binom{K+1}{2}^{K}))$、追加空間 $O(N\min(N,K+1))$。
小さい $K$ 用。残りが $m$ 点で $\lceil m/2\rceil$ 本以上使える場合は、点を順に2個ずつ結んで終了する。$K=0$ でも全座標を検査し、空入力のみ覆える。空入力の処理は定数時間・領域。

## 検証問題

- [Codeforces 961D: Pair Of Lines](https://codeforces.com/problemset/problem/961/D)（$K=2$ の判定）
