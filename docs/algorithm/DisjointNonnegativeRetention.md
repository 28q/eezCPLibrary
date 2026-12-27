---
title: 和が非負の区間だけを残して保持点数を最大化する
documentation_of: ../../daily/algorithm/DisjointNonnegativeRetention.hpp
---

整数列から互いに重ならない連続区間を選ぶ。各区間の和が零以上という条件で、残る要素の総数を最大化する。

## API

`eez::daily::disjoint_nonnegative_retention(a)`

保持点数と、それを達成する0始まり半開区間の列。 空集合を許す。隣接する選択区間は別々でも連結してもよい。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/DisjointNonnegativeRetention.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=disjoint_nonnegative_retention({1,-10,2}); assert(p.kept==2);
}
~~~

## 成立する理由

累積和を $S$ とすると $[j,i)$ を足せる条件は $S_j\le S_i$。得点は $i+\mathrm{dp}_j-j$ となる。累積和順の木に復元添字付き最大値を登録し、不採用の選択肢と比較する。

**関連問題：** [CF1788E](https://codeforces.com/contest/1788/problem/E)
