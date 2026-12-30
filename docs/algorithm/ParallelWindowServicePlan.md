---
title: 時間窓・処理量付きの割込可能並列スケジューリングの可否・構成
documentation_of: ../../daily/algorithm/ParallelWindowServicePlan.hpp
---

## 問題

利用者ごとに開始・終了時刻と必要なサービス量がある。時間ごとに全体で指定枠数、各利用者は同時に高々一枠を使用できる。中断可能な割当を構成する。

## API

`assign(jobs, machines)`。`Job{release,deadline,amount}` は非負の整数時刻と必要量。`nullopt` は不可能。可能なら各仕事の重ならない担当半開区間（時刻順）を返す。枠の区別は不要。

## 計算量

仕事数 $N$、異なる端点数 $K$、フロー網の頂点数 $V=O(N+K)$、辺数 $E=O(NK+N+K)$。時間 $O(V^2 E)$、空間 $O(E+V)$。

## なぜ正しいか

端点の間では利用可能な仕事が変わらない。各仕事から各区間への流量を区間幅で制限し、区間の総量を幅×枠数で制限する。整数フローを各区間で幅を周期とする時刻列に続けて詰めると、一仕事が一周を超えず、同時使用も枠数以下になる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ParallelWindowServicePlan.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using P = ParallelWindowServicePlan;
    auto plan=P::assign({{0,2,2},{0,2,2}},2);
    assert(plan && plan->size()==2);
    assert(!P::assign({{0,2,2},{0,2,1}},1));
}
~~~
{% endraw %}
