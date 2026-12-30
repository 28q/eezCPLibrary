---
title: 二変数への単位増加割当による時系列の下限制約充足数最大化
documentation_of: ../../daily/algorithm/SequentialAttributeChecks.hpp
---

時系列の整数列を処理する。0 なら二つの変数の片方を1増やす。正の値は第1変数、負の値は第2変数への下限制約（絶対値）とし、充足した制約数を最大化する。

## API

`eez::daily::sequential_attribute_checks(events)`

条件を満たした回数の最大値を返す。能力はともに 0 から開始する。 獲得点の再配分は不可。INT_MIN の条件も安全に処理する。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N+Z^2)$ 時間、$O(Z)$ 空間。$Z$ は配点イベントの数。

## 使用例

~~~cpp
#include "daily/algorithm/SequentialAttributeChecks.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(sequential_attribute_checks({0,1,-1,0,2})==2);
}
~~~

## 成立する理由

獲得済みの点数が固定なら第一能力を決めるだけで第二能力も定まる。次の配点までの各条件は、満たす配分の連続範囲に 1 を足す差分更新になる。配点時だけ左右二つの遷移を比較する。

**関連問題：** [CF2025D](https://codeforces.com/contest/2025/problem/D)
