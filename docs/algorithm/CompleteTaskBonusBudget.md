---
title: 同型の課題ごとに全小問の完了ボーナスがある時間内得点を最大化する
documentation_of: ../../daily/algorithm/CompleteTaskBonusBudget.hpp
---

同じ構成の課題が $N$ 個ある。各小問は一度だけ解けて1点、同じ課題を全て解くと追加で所定点を得る。全課題の同じ番号の小問は同じ時間を要する。 時間上限内の最大得点を返す。

## API

`complete_task_bonus_budget(tasks,times,budget,bonus=1)`。1課題1〜1000小問、各所要時間は正、課題数は1万以下。

~~~cpp
#include "daily/algorithm/CompleteTaskBonusBudget.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>t{1,5}; assert(complete_task_bonus_budget(2,t,7)==4);
}
~~~

## 正当性と計算量

完答する課題数を決めその分を先に支払う。他の課題は少なくとも一問残すので、最大時間の小問を候補から外してよい。残った小問は各1点で、各型は未完の課題数まで選べるから、所要時間が短い順が最適。すべての完答数を比較する。

小問種類数 $K$、可能な完答数の最大値 $F$ として時間 $O(K\log K+(F+1)K)$、空間 $O(K)$。
