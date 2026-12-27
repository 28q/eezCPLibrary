---
title: 高優先度が残る間は先頭を末尾に回す印刷キューの完了順を求める
documentation_of: ../../daily/algorithm/RotatingPriorityPrintOrder.hpp
---

優先度つきジョブが順に並ぶ。先頭が今の最高優先度なら印刷し、それ以外は列末尾へ回す。 全ジョブの実行順と各ジョブの完了順位を返す。

## API

`rotating_priority_print_order(priorities)`。ジョブ番号は0始まり、完了順位は1始まり。

~~~cpp
#include "daily/algorithm/RotatingPriorityPrintOrder.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t> p{1,1,9,1,1,1}; auto a=rotating_priority_print_order(p); assert(a.rank[0]==5);
}
~~~

## 正当性と計算量

優先度の高い組から順に全て印刷される。一組を取り出すときは、前の組で最後に印刷した位置の次から元の添字の円周順に進む。組ごとの整列済み添字に二分探索すると、一件ずつの待ち行列回転を省略できる。

時間 $O(N\log N)$、空間 $O(N)$。
