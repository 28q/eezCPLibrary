---
title: 再訪間隔制約付き各時刻一指定点訪問の最大往復距離最小化
documentation_of: ../../daily/algorithm/RegrowingCropsDailyReturnRadius.hpp
---

## 問題

道路と採集地点が与えられる。各日必ず一箇所で収穫して自宅に戻り、採集場所ごとに再生待ち日数がある（全地点で共通）。日ごとの最大移動距離を最小化する。

## API

`minimum(n,roads,home,crops,k,days)`。`Road{a,b,length}` は非負長の双方向路。収穫地点は相異なり、一度収穫すると $K$ 日後に再使用可能。日数 0 は距離 0。続行不能は `nullopt`。

## 計算量

時間 $O((N+M)\log(N+M)+C\log C)$、空間 $O(N+M+C)$。

## なぜ正しいか

最初の $\min(K,D)$ 日ではすべて異なる採集地が必要。この数だけ近い到達可能な地点を選んで順番に使えば、$D>K$ なら $K$ 日ごとの循環で採集を続けられる。従って選んだ中の最遠地点までの往復距離が答え。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/RegrowingCropsDailyReturnRadius.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using A=RegrowingCropsDailyReturnRadius;
    assert(A::minimum(3,{{0,1,1},{1,2,1}},0,{1,2},2,4)==4);
}
~~~
{% endraw %}
