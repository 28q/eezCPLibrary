---
title: 無限二値格子の近傍ビットパターンに依存する同時更新
documentation_of: ../../daily/algorithm/InfiniteNeighborhoodImage.hpp
---

無限に同じ画素が続く背景と、その例外の有限点集合を与える。各点の3×3近傍を上から行順に9ビットとして読み、512要素表に従う次世代画素へ一斉更新する。

## API

`infinite_neighborhood_image(background,exceptions,table,steps)`。表は0/1文字列。返値の例外は64bit(行,列)。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/InfiniteNeighborhoodImage.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    std::string t(512,'0'); t[0]='1'; auto z=infinite_neighborhood_image(false,{},t,1); assert(z.background && z.exceptions.empty());
}
~~~
{% endraw %}

## 正当性

背景から離れた例外が3×3内にない点は、近傍が全背景なので新背景と必ず同じになる。新しい例外の候補は旧例外の周囲9点に限り、その近傍を厳密に照合すれば有限表現のまま無限画像を追える。

## 計算量・制約

各段の例外数を $E_t$ として、初期集合の構築後に $O(\sum_t(1+E_t\log(E_t+2)))$ 時間、$O(1+\max E_t)$ 補助空間。
