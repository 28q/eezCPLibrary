---
title: 円環上の巡回シフト費用と位置別取得費用の総和最小化
documentation_of: ../../daily/algorithm/CyclicPurchaseRotations.hpp
---

各位置の取得費用が固定され、1回の有料操作で全要素を円環上で1つ巡回シフトできる。各要素を一度ずつ取得する最小費用を求める。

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
