---
title: 隣接差 ±1 の段差ごとに長さ L の平坦区間を割り当てる行・列
documentation_of: ../../daily/algorithm/RunwayRampLines.hpp
---

高さの整数盤と斜面長 L に対し、各行・列を一端から他端へ移動可能にできるか求める。高さ差1の段では低い側に L セルの平坦地が必要で、斜面同士は一セルも共有できない。

## API

`runway_ramp_lines(a,length)`。行と列は個別に判定する。異なる路線の斜面の干渉は考えない。長さは正。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RunwayRampLines.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=runway_ramp_lines({{2,1,1,1,2}},2);
    assert(p.first.empty()&&p.second.size()==5);
}
~~~
{% endraw %}

## 正当性

段差に接する低地上の斜面位置は必然的に決まる。一定高さの連ごとに、左が高ければ冒頭 L セル、右が高ければ末尾 L セルが必要。同じ連に必要な長さの和と連長を比較すれば、重なりも同時に判定できる。

## 計算量・制約

時間 $O(HW)$、結果を除く追加領域 $O(1)$。縦横正。
