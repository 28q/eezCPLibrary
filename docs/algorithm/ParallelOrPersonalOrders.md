---
title: 並列処理と直列処理を選べるタスクの最短完了時刻
documentation_of: ../../daily/algorithm/ParallelOrPersonalOrders.hpp
---

タスク $i$ について並列処理なら時間 $a_i$、共有の直列処理器なら時間 $b_i$ がかかる。並列処理は同時に開始でき、直列処理とも同時進行できる。 全タスクの最短完了時刻を求める。

## API

`minimum_parallel_personal_time(orders)`。各 `FulfillmentTime` は `{並行時間,個人時間}` の非負32ビット対。空でもよい。件数は32ビット以内、返り値は64ビット。

~~~cpp
#include "daily/algorithm/ParallelOrPersonalOrders.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<FulfillmentTime> a{ {3,10}, {8,2}, {9,2} };
    assert(minimum_parallel_personal_time(a)==4);
}
~~~

## 正当性と計算量

配送の最大時間を固定したら、それ以下の全品を配送に回しても最大配送時間は増えず、逐次分のみ減る。よって $a_i$ 昇順の接頭辞を配送、残りを個人受取とする分け方に最適解がある。

品数 $N$ に対して時間 $O(N\log N)$、追加空間 $O(N)$。
