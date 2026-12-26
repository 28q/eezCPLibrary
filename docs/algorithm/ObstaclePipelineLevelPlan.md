---
title: 障害区間をまたぐ二段高パイプラインの最小費用
documentation_of: ../../daily/algorithm/ObstaclePipelineLevelPlan.hpp
---

## 問題

一列の区間と障害位置に対し、障害を越える二段高のパイプを敷く。支柱高と管長の総費用の最小値を求める。

## API

`obstacle_pipeline_level_cost(blocked, pipe_unit, pillar_unit)`。`blocked` の各文字は `0/1`。高さは 1/2、障害区間は両端高さ 2 が必要。各区間の水平長は 1、段差は追加の管長になる。費用単価は `uint32_t`。表現範囲を超える最小値は例外。

## 計算量

時間 $O(N)$、補助空間 $O(1)$。

## なぜ正しいか

区間境界の高さが同じなら将来の敷設可能性は過去によらない。合法な前後の高さを全列挙し、水平管・縦管・次の支柱をちょうど一度ずつ加算する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ObstaclePipelineLevelPlan.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(obstacle_pipeline_level_cost("010",1,1)==11);
    assert(!obstacle_pipeline_level_cost("1",1,1));
}
~~~
{% endraw %}
