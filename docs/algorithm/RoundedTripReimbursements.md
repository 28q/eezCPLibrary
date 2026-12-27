---
title: 最終負担を一セント以内にそろえる旅行精算で、お金を動かす総量を最小化する
documentation_of: ../../daily/algorithm/RoundedTripReimbursements.hpp
---

各人の支払済み額を最小通貨単位の非負整数で与える。任意の二人間で、整数額の精算を行う。 最終負担の差を高々1にするときの最小移動金額と、達成できる各人の最終負担を返す。

## API

`rounded_trip_reimbursements(paid)`。各額 $10^{12}$ 以下、100万人以下。最終負担が元より小さければその差を受け取る人。

~~~cpp
#include "daily/algorithm/RoundedTripReimbursements.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint64_t>a{1000,2000,3000}; assert(rounded_trip_reimbursements(a).transferred==1000);
}
~~~

## 正当性と計算量

総額保存により最終負担は平均の床・天井の二値で、その人数も決まる。大きい最終負担を元支払額の大きい人に割り当てると絶対差総和は最小（逆のペアは交換できる）。受取る差の合計だけを、払う側と直接精算すればその金額で達成する。

時間 $O(N\log N)$、空間 $O(N)$。
