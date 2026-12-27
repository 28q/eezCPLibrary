---
title: 全科目を合格させた上で、総勉強時間の範囲内で得点和を最大化する
documentation_of: ../../daily/algorithm/PassingCourseHourAllocation.hpp
---

各科目について、1時間以上の各勉強時間に対応する得点と、全体で使える時間が与えられる。 各科目で最低点以上を取り、得点和が最大となる配分とその和を返す。無理なら解なし。

## API

`passing_course_hour_allocation(grades,hours,pass=5)`。科目数100以下、時間500以下。得点は符号付き32ビットで単調性不要、余り時間は使わなくてよい。

~~~cpp
#include "daily/algorithm/PassingCourseHourAllocation.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::vector<std::int32_t>> a{ {5,9},{6,7} }; auto z=passing_course_hour_allocation(a,3); assert(z->marks==15 && z->hours[0]==2);
}
~~~

## 正当性と計算量

処理した科目数と使用時間を固定すると残りの配分に影響するのはこれまでの最大得点だけ。次の科目では合格できる時間だけを全て試し、最適遷移を保存して使った時間を復元する。

科目数 $N$、予算 $H$ で時間 $O(NH^2)$、空間 $O(NH)$。
