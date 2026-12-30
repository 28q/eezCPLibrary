---
title: 先行関係DAGと時刻ごとの処理数上限による最少時刻数
documentation_of: ../../daily/algorithm/SemesterCappedPrerequisitePlan.hpp
---

## 問題

各科目の先修関係と一学期の履修上限 K に対し、全科目を取り終える最小学期数と履修計画を求める。

## API

`semester_capped_prerequisite_plan(n, before, k)`。辺 `(a,b)` は a を b より前の学期に修了する制約。$0\le N\le18$、$K>0$。

## 計算量

時間 $O(3^N+N2^N+M)$、空間 $O(2^N+N)$。

## なぜ正しいか

履修済み集合だけで次学期の選択肢は決まる。同時に履修できる候補の一部を後ろに送って有利になることはなく、空きがあれば前倒ししてよい。このため候補全体またはちょうど $K$ 科目の部分集合への遷移だけで最短学期数を得られる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SemesterCappedPrerequisitePlan.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto p=semester_capped_prerequisite_plan(4,{{0,2},{1,2},{2,3}},2);
    assert(p && p->size()==3);
}
~~~
{% endraw %}
