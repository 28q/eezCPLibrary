---
title: 単色の長方形に分けるギロチン切断の最小回数
documentation_of: ../../daily/algorithm/MonochromeGuillotineCuts.hpp
---

整数色の長方形盤面に対し、現在の一片を端から端まで水平または垂直に切る。すべての片が単色になる最小切断回数と切り方を求める。

## API

`monochrome_guillotine_cuts(q,max_states=1000000)`（名前空間 `eez::daily::board`）

`GuillotinePlan{verdict,cuts}`。`solved` なら最少手順（親片の半開座標、向き、切れ目）。`state_limit` は未計算であって不可能ではない。単色または空なら上限にかかわらず切断なし。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/MonochromeGuillotineCuts.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=monochrome_guillotine_cuts({{1,1},{2,2}});
    assert(p.verdict==CutVerdict::solved && p.cuts.size()==1);
}
~~~
{% endraw %}

## 判定の根拠

最初の切り方を一つ選べば両側は独立な同種の問題。単色なら零回、それ以外では各切れ目について両片の最小値の和に一を足して最小を取る。異色の上下隣接・左右隣接ペアの二次元累積和により、ある片に異色があるかを定数時間で判定する。

## 計算量と契約

$S=H(H+1)W(W+1)/4$ として、上限内なら時間 $O(S(H+W))$、空間 $O(S)$。 幅ゼロの入力も行数に比例する形状検査を行う。行長が不揃いなら `invalid_argument`。各辺とセル数は `INT_MAX-1` 以下。
