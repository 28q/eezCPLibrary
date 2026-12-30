---
title: 順序固定タスクを締切までに処理する最小並列数
documentation_of: ../../daily/algorithm/MinimumDanceStage.hpp
---

## 問題

演目を入力順に、空き枠ができた瞬間に開始する。各演目の時間と全体の締切から、全演目を締切内に終えられる最小の並列枠数を求める。

## API

`minimum_dance_stage(durations,deadline)` は枠数または `nullopt`。時間は非負32ビット、締切は非負64ビット。空の演目列は0枠。

## 計算量

演目数 $N$ に対して $O(N\log^2 N)$ 時間、$O(N)$ 領域。

## なぜ正しいか

枠数を決めると、最も早く空く枠に次の演目を置くだけで実際の開始時刻を再現できる。枠を増やした運行では、各演目の開始時点でそれ以前に終了した演目の数は元の運行以上であることが帰納的に従う。全体の終了時刻は増えないため枠数を二分探索できる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/MinimumDanceStage.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<unsigned> d{4,7,8,6,4};
    assert(minimum_dance_stage(d,10)==4);
}
~~~
{% endraw %}
