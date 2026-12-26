---
title: 指定寸法の一領域を市松模様にする最少塗り替え
documentation_of: ../../daily/algorithm/CheckerPatchRepaints.hpp
---

二値盤の中から指定された縦横の長方形を一つ選び、セルを個別に塗り替えてその部分だけを市松模様にする。左上をどちらの色にしてもよいときの最少回数と配置を求める。

## API

`checker_patch_repaints(g,height,width)`。両寸法が正で盤に収まること。同点では行優先の左上座標を優先する。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/CheckerPatchRepaints.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=checker_patch_repaints({"000","010"},2,2);
    assert(v.edits==1);
}
~~~
{% endraw %}

## 正当性

盤全体に固定した市松色との不一致を0/1にする。区間内の不一致数を m とすれば、逆配色への不一致数は面積−m。2D累積和で各候補を定数時間で調べると最少が得られる。

## 計算量・制約

時間・領域 $O(HW)$。
