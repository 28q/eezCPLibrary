---
title: 指定区間だけを一度ずつ減らして最大値と最小値の差を広げる
documentation_of: ../../daily/algorithm/SelectableIntervalSpread.hpp
---

整数列と選択可能な半開区間が与えられる。選んだ各区間を一回ずつ一減らして、完成列の最大値と最小値の差を最大化する。

## API

`eez::daily::selectable_interval_spread(a,intervals)`

最大差、最小位置・最大位置と、選ぶ区間の元添字。 操作しないことも可能。区間は非空。空列・区間なしでは差零、両位置は -1。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O((N+Q)\log N)$ 時間、$O(N+Q)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/SelectableIntervalSpread.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=selectable_interval_spread({1,1,1},{ {0,2},{0,1} }); assert(p.spread==2 && p.selected.size()==2);
}
~~~

## 成立する理由

最小位置を固定すると、それを含む区間をすべて選び、含まないものを一つも選ばない形が劣らない。他位置との差は各区間独立に広がるか不変だからである。最小位置を掃引し、区間加算と全体最大を管理する。

**関連問題：** [CF1108E2](https://codeforces.com/contest/1108/problem/E2)
