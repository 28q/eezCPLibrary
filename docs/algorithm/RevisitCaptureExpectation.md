---
title: 各地点で一度だけ成功する試行の期待収集数を最大化する経路
documentation_of: ../../daily/algorithm/RevisitCaptureExpectation.hpp
---

セルごとの独立な成功確率、開始点と歩数 S に対し、上下左右へ S 回歩く固定経路を選ぶ。入るたびに未収集のセルで試行し、成功時はそのセルを以後収集できないときの最大期待収集数を求める。

## API

`revisit_capture_expectation(probabilities,start,steps)`。開始地点は最初の到着と数えない。確率は long double の0から1。S≤12。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RevisitCaptureExpectation.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=revisit_capture_expectation({{0.5L,1.L}},{0,0},3); assert(p && p->expected==1.5L && p->path=="EWE");
}
~~~
{% endraw %}

## 正当性

セルへの k 回目の訪問の限界期待値は、前の k−1 回すべて失敗し今回成功する確率 p(1−p)^(k−1)。セルごとに未収集確率を更新・巻き戻ししながら全固定経路を調べ、期待値の線形性で足す。

## 計算量・制約

時間 $O(HW+4^S)$、空間 $O(HW+S)$。観測に応じて経路を変える戦略は扱わない。
