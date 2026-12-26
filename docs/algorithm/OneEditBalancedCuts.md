---
title: 一点を指定値に変えて等和の分割点を最多にする
documentation_of: ../../daily/algorithm/OneEditBalancedCuts.hpp
---

整数列の高々一点を値 $K$ に書き換える。左右がともに空でなく、和が等しい分割点の個数を最大化する。

## API

`eez::daily::one_edit_balanced_cuts(a,replacement)`

最多個数 `cuts`、変更位置 `position`（不要なら `nullopt`）。 位置は0始まり。長さ1以下では0個。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間・$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/OneEditBalancedCuts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto x=one_edit_balanced_cuts({2,-1,2},3);
    assert(x.cuts==1 && x.position.has_value());
}
~~~

## 成立する理由

各分割点に左和−右和を記録する。点 $i$ を $d$ だけ増やすと、変更点が右側にある分割は差が $d$ だけ減り、左側にある分割は $d$ だけ増える。分割点を二つの頻度表で管理し、$i$ を進めるごとに一つ移すと全変更候補を評価できる。

**関連問題：** [LC2025](https://leetcode.com/problems/maximum-number-of-ways-to-partition-an-array/)
