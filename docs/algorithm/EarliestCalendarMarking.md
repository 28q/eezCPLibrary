---
title: 一点単位減算・時刻別指定0要素の確定による最小完了時刻
documentation_of: ../../daily/algorithm/EarliestCalendarMarking.hpp
---

非負整数列と時刻ごとの指定添字が与えられる。各時刻に正の任意要素を1減らす、当日指定の0要素を確定する、または何もしない。全要素を確定する最短時刻を求める。 最短日程の全操作。

## API

`eez::daily::earliest_calendar_marking(p,calendar)`

calendar は添字または −1（印不可）。出力は index=-1 で待機、mark=true で印、その他は減算。不正・不能は std::nullopt。

**計算量：** 日数 $D$ として $O((N+D)\log(D+2))$ 時間、$O(N+D)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/EarliestCalendarMarking.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{1,0},d{1,-1,0};
    auto a=earliest_calendar_marking(p,d);
    assert(a && a->size()==3 && a->back().mark);
}
~~~

## 成立する理由

終点日を固定し、それぞれの印をその添字を指す最後の日に遅らせれば、事前の減算に使える機会は失われない。各印の締切までに必要な減算数が、そこまでの印以外の日数以下であれば、締切順に減算して間に合う。この成立条件で終点日を二分探索する。
