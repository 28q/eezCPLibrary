---
title: 疎な障害物付き巨大格子で右・下方向直進2回以内の到達セル数
documentation_of: ../../daily/algorithm/TwoRookReachCount.hpp
---

長方形盤の障害セルを座標列で与える。左上から右または下に障害を越えず任意距離を進む手を2回まで使い、到達できる異なるセル数を求める。

## API

`two_rook_reach_count(h,w,blocked)`。左上セルは空であること。障害の重複指定は許容。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/TwoRookReachCount.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(two_rook_reach_count(2,3,{{0,1}})==4);
}
~~~
{% endraw %}

## 正当性

右→下で到達できる各列の先頭区間と、下→右で届く各行の先頭区間を足して共通部分を引く。行を上から走査し、まだ最初の障害に達していない横始動の列を Fenwick 木に保てば、その行の縦始動区間との重複数を得られる。

## 計算量・制約

障害数 $M$ として時間 $O(M+(H+W)\log(W+1))$、領域 $O(H+W)$。
