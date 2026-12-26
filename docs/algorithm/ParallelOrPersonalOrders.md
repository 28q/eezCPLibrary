---
title: 並行配送と一人の逐次受取を組み合わせる
documentation_of: ../../daily/algorithm/ParallelOrPersonalOrders.hpp
---

品ごとに配送に任せたときの時間 $a_i$ と、自分が取りに行く時間 $b_i$ がある。配送は全件同時開始、自分は受取を一件ずつ行い、両方を並行できる。 すべて受け取るまでの最短時間を求める。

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
