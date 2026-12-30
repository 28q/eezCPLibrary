---
title: max C[i]+区間長×sum R[i] が上限以下の最長区間
documentation_of: ../../daily/algorithm/ContiguousRobotBudget.hpp
---

起動費 $C_i$ と単位運転費 $R_i$ を持つロボット列がある。連続区間を稼働させる費用が $\max C_i+L\sum R_i$ のとき、予算内で最長の区間を求める。

## API

`eez::daily::contiguous_robot_budget(charge,running,budget)`

最長区間の半開端点。並ぶときは最左。 両列は同長かつ非負、予算も非負。稼働不能なら `[0,0)`。積を直接評価せず除算で比較する。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/ContiguousRobotBudget.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=contiguous_robot_budget({3,6,1,3,4},{2,1,3,4,5},25); assert(p.first==0 && p.second==3);
}
~~~

## 成立する理由

費用は非負なので右端を延ばすと下がらず、左端を縮めれば上がらない。区間最大費は減少キュー、累積運転費は加減で維持し、各右端について最長の実行可能区間を調べる。

**関連問題：** [LC2398](https://leetcode.com/problems/maximum-number-of-robots-within-budget/)
