---
title: 同一直線上にある三点組の数
documentation_of: ../../daily/geometry/CollinearTripleCount.hpp
---

## 問題

整数座標の点列に対して、異なる入力番号からなる三点組のうち、同一直線上にある組と正の面積の三角形をなす組を数える。
各点を含む三点組についても同様に数える。同じ位置の点を別の入力番号で選べる。

## API

- `eez::daily::collinear_triple_counts(points)`：`IntPoint` の列を渡す。返値の `collinear` と `noncollinear` は全体の組数。
- `collinear_through[i]`、`noncollinear_through(i)` は0始まりの番号 $i$ を含む組の数。番号は順不同。同じ座標の点を2個以上含む組は面積0。
  `noncollinear_through(i)` の範囲外の番号は `std::out_of_range`。点数が3未満なら有効な各番号の個数は0。
- 各座標は $[-10^9,10^9]$。範囲外なら `invalid_argument`。点数上限は $4\,800\,000$、超過なら `length_error`。個数は `uint64_t`。

~~~cpp
#include "daily/geometry/CollinearTripleCount.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const IntPoint p[]{ {0,0}, {0,0}, {2,0}, {0,1} };
    const auto count = collinear_triple_counts(p);
    assert(count.collinear == 2 && count.noncollinear == 2);
    assert(count.collinear_through[0] == 2 && count.noncollinear_through(0) == 1);
}
~~~

## 計算量

同じ座標の点をまとめ、基準点からの差分を符号込みで正規化する。向きが逆でも同じ直線の組として数える。
各組が基準番号ごとの集計に3回現れるので、合計を3で割る。

入力長 $N$、異なる座標数 $U$ に対して時間 $O(N\log(N+1)+U^2\log(U+1))$、領域 $O(N+U)$。
$N$ の上限は個数の型に由来し、$U$ が大きい場合は二乗時間に注意。

## 検証問題

- [AtCoder ABC224 C: Triangle?](https://atcoder.jp/contests/abc224/tasks/abc224_c)（座標が重複しない場合の非共線な組の数）
