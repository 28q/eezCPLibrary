---
title: 二種の能力値へ獲得点を配り時系列の条件を最大数満たす
documentation_of: ../../daily/algorithm/SequentialAttributeChecks.hpp
---

時系列イベント列で、0 なら二つの能力の片方を 1 上げ、正の値は第一能力、負の値は第二能力に対する下限制約を表す。満たせる条件の最大数を求める。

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
