---
title: 長さ固定の区間反転による一点の禁止位置回避最短遷移
documentation_of: ../../daily/algorithm/BannedPositionReversalToken.hpp
---

## 問題

直線上の駒を含む長さ K の区間を反転できる。禁止位置への着地を避けたときの、全位置への最少手数を求める。

## API

`banned_position_reversal_token(n, start, k, banned)`。$1\le K\le N$、始点を禁止できない。

## 計算量

時間 $O(N\log N+B)$、空間 $O(N)$。

## なぜ正しいか

駒が $x$ にあり反転の左端が $l$ なら新位置は $2l+K-1-x$。許される左端は連続区間なので、新位置は同じ偶奇の区間に尽きる。未訪問位置を偶奇別の順序集合で管理し、BFS の最初の到達時に除く。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/BannedPositionReversalToken.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert((banned_position_reversal_token(4,0,4,{1,2})==std::vector<int>{0,-1,-1,1}));
}
~~~
{% endraw %}
