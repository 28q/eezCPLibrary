---
title: 待ち時間が本人の処理時間以下になる客を最も多くする並び順を作る
documentation_of: ../../daily/algorithm/PatientServiceQueueOrder.hpp
---

各客の非負の処理時間があり、全員を一列に自由に並べ替える。列の先頭から一人ずつ連続処理する。 待ち時間が処理時間以下になる人数の最大値と、その人数を達成する全員の順序を返す。

## API

`patient_service_queue_order(times)`。非負32ビット、件数100万以下。順序は0始まりの客番号。

~~~cpp
#include "daily/algorithm/PatientServiceQueueOrder.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{15,2,1,5,3};assert(patient_service_queue_order(a).satisfied==4);
}
~~~

## 正当性と計算量

条件を満たさない客は後ろに送ってよい。満たす客だけを並べた列は、前により長い所要時間があると後者が満たせなくなるため、短い順にできる。次に入れられる最短客を選ぶと、同人数を選ぶ他の列よりも待ち時間が増えず、次の選択を妨げない。

時間 $O(N\log N)$、空間 $O(N)$。
