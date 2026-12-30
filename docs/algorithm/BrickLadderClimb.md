---
title: 上昇差分和の予算と免除個数上限付き最遠到達位置
documentation_of: ../../daily/algorithm/BrickLadderClimb.hpp
---

## 問題

高さの列に対し、登る段差はその高さ分のレンガか1本のはしごを使い、下りは無料とする。最遠到着点と道具割当を求める。

## API

`brick_ladder_climb(height,bricks,ladders)` は最遠位置 furthest と、はしごを使う辺番号列を返す。

建物0から順番に進む。飛び越し不可。使わなかった資材は余ってよい。

## 計算量

N は建物数、L ははしご数。 時間 $O(N\log(L+2))$、領域 $O(\min(N,L)+1)$。

## なぜ正しいか

通過した登りのうち最大の L 個にはしごを当てるとレンガ消費を最小にできる。新しい登りごとにこの集合をヒープで保ち、これでも足りない最初の辺で止める。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/BrickLadderClimb.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto p=brick_ladder_climb(std::vector<int>{4,8,5,7},2,1); assert(p.furthest==3 && p.ladder_edges[0]==0);
}
~~~
{% endraw %}
