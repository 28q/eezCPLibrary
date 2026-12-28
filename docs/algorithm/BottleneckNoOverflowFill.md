---
title: 全ての容器に一個ずつ中身を入れ、あふれない割当で最低充填率を最大化する
documentation_of: ../../daily/algorithm/BottleneckNoOverflowFill.hpp
---

容量が正の容器と非負の内容量が同数ある。各内容物を分割せず一つの容器に割り当て、容量を超える割当は禁止する。 全容器の最低充填率が最大になる割当を、最適な既約分数とともに返す。解なしも区別する。

## API

`bottleneck_no_overflow_fill(amounts,capacities)`。容量・内容量は32ビット、空入力の率は1/1。assignmentは元の内容物番号から容器番号。

~~~cpp
#include "daily/algorithm/BottleneckNoOverflowFill.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{2,4},c{5,3};auto z=bottleneck_no_overflow_fill(a,c);assert(z && z->numerator==2 && z->denominator==3);
}
~~~

## 正当性と計算量

小さい内容物がより大きい容器に入る逆転を解消すると、小さい内容物は小さい容器に移り比率が改善し、大きい内容物の新比率も小さい内容物の旧比率以上。収容可能性も保たれる。従って昇順同士で割り当てるのが最適。

時間 $O(N\log N)$、空間 $O(N)$。比率は64ビットの交差積で比較する。
