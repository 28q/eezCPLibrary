---
title: 価格の並びを回転させながら全種類を最安で集める
documentation_of: ../../daily/algorithm/CyclicPurchaseRotations.hpp
---

各位置の購入価格が固定され、一度の有料操作で品種だけが円環上を一斉に一つ進む。全種類を一度ずつ購入する最小費用を求める。

## API

`eez::daily::cyclic_purchase_rotations(price,fee)`

最小総額 `cost` と必要な一括回転数 `rotations`。 価格と回転料は非負整数。違反は `invalid_argument`。空列は費用・回転数とも0。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N^2)$ 時間・$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/CyclicPurchaseRotations.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto x=cyclic_purchase_rotations({20,1,15},5);
    assert(x.cost==13 && x.rotations==2);
}
~~~

## 成立する理由

回転数を固定すれば、各品種はそれまで見た最安値で独立に買える。回転数を一つ増やすたび各品種の候補を一つ追加する。一周した後は新しい価格が現れず回転料は非負なので、$0$ 回から $N-1$ 回までで十分。

**関連問題：** [LC2735](https://leetcode.com/problems/collecting-chocolates/)

同じ操作を扱う [AGC004 B](https://atcoder.jp/contests/agc004/tasks/agc004_b) は別件として数えない。
