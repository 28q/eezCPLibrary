---
title: 午前・午後の勤務を一対一で割り当て、定時を超える時間の合計を最小化する
documentation_of: ../../daily/algorithm/OvertimeRoutePairs.hpp
---

午前と午後に同数の勤務がある。各人の担当が一つずつになるよう組み合わせ、二勤務の合計が定時 $D$ を超えた分だけ時間外とする。 最小の時間外合計と、午前ごとの午後番号を返す。

## API

`overtime_route_pairs(morning,evening,limit)`。勤務長は非負32ビット、定時は非負64ビット。正解が64ビットを超すときは例外。

~~~cpp
#include "daily/algorithm/OvertimeRoutePairs.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{1,8},b{2,10}; assert(overtime_route_pairs(a,b,10).excess==1);
}
~~~

## 正当性と計算量

$f(x)=\max(0,x-D)$ の増分は $x$ に対して非減少。長い午前に長い午後、短い午前に短い午後を割り当てていたら、午後同士を交換して超過合計が増えることはない。逆順になるまで交換してよい。

時間 $O(N\log N)$、空間 $O(N)$。
