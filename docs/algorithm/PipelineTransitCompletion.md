---
title: 直列工程の単位時刻容量・処理時間付きの最終完了時刻
documentation_of: ../../daily/algorithm/PipelineTransitCompletion.hpp
---

## 問題

各段は一刻に定員まで発車し、所定の移動時間を経て次段へ。全員初めに一箇所から出発し、最後の到着時刻を求める。

## API

`pipeline_completion(people,stages)`。`PipelineStage{seats,transit}` の定員は毎時刻の発車上限、到着した時刻に次段へ乗れる。人数 0・段数 0 は時刻 0、利用不能は `nullopt`。総時間の桁あふれは `overflow_error`。

## 計算量

段数 $D$ として時間 $O(D)$、空間 $O(1)$。

## なぜ正しいか

最小定員を $B$ とすると、最も細い区間を通るには最初と最後の発車時刻の差が少なくとも $\lfloor(P-1)/B\rfloor$。全区間の移動時間は別途必ずかかる。最初から $B$ 人ずつ、各時刻に送り出せばどの段でも待機せず両下界の和が実現する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/PipelineTransitCompletion.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<PipelineStage> p{{3,2},{2,1},{4,3}};assert(pipeline_completion(5,p)==8);
}
~~~
{% endraw %}
