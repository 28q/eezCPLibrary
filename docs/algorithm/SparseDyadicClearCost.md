---
title: 疎な二冪区間を一括消去または二分して最小費用で空にする
documentation_of: ../../daily/algorithm/SparseDyadicClearCost.hpp
---

長さ $2^H$ の整数区間に点が複数置かれる。空区間の一括処理は $A$、非空は $B$×長さ×点数。二等分して両側を個別処理する選択も許し、最少費用を求める。

## API

`eez::daily::sparse_dyadic_clear_cost(height,positions,empty_cost,unit_cost)`

初期区間全体を空にする最小費用。 $0\le H\le32$。位置は0始まり、同一位置の重複可。費用は非負 int64_t。最適値が int64_t を超えると overflow_error。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N+NH)$ 時間、$O(N+H)$ 空間（空入力は定数時間）。

## 使用例

~~~cpp
#include "daily/algorithm/SparseDyadicClearCost.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(sparse_dyadic_clear_cost(2,{0,3},1,1)==4);
}
~~~

## 成立する理由

点を整列して持てば、区間の点数と両側の範囲は二分探索で取り出せる。非空区間だけ深く展開し、一括費用と両子の最適値の和を比較する。値が大きい候補だけを飽和させ、安い分割を失わない。

**関連問題：** [CF1111C](https://codeforces.com/contest/1111/problem/C)
