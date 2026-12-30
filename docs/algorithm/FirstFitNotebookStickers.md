---
title: 図形の 90 度回転付き辞書順最初の非交差配置の逐次構成
documentation_of: ../../daily/algorithm/FirstFitNotebookStickers.hpp
---

空の方眼ノートと二値シール列に対し、各シールを0・90・180・270度の順、各向きでは左上座標の行優先順で試す。既存の着色部と重ならない最初の位置に貼り、なければ飛ばす。

## API

`first_fit_notebook_stickers(h,w,stickers)`。貼るのはシールの1セルだけだが、0を含めた外形矩形全体がノート内に収まること。シールは非空・1を含む。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/FirstFitNotebookStickers.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto x=first_fit_notebook_stickers(2,1,{{"11"}});
    assert(x.placement[0]->quarter_turns==1 && (x.board==Bits{"1","1"}));
}
~~~
{% endraw %}

## 正当性

向きと座標の優先順位に従って全候補を調べ、着色集合が交わらない最初の候補を即時確定する。その確定盤を次の入力として繰り返せば逐次規則に厳密に一致する。

## 計算量・制約

シール面積を $A_i$ として時間 $O(HW+\sum_i (HW+1)A_i)$、出力以外の領域 $O(\max_i A_i)$。
