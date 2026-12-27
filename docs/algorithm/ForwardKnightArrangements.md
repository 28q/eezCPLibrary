---
title: 二種類の前進ナイト跳躍だけで到達する経路数を求める
documentation_of: ../../daily/algorithm/ForwardKnightArrangements.hpp
---

原点から(1,2)か(2,1)だけで非負格子点(X,Y)へ進む。到達可能性、各跳躍を何回使うか、異なる並べ方の数を求める。

## API

`forward_knight_arrangements(x,y,step_limit=2000000)`。座標は非負32bit。必要歩数が上限または法以上なら例外。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ForwardKnightArrangements.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=forward_knight_arrangements(3,3); assert(v && v->one_two==1 && v->count==2);
}
~~~
{% endraw %}

## 正当性

(1,2)をa回、(2,1)をb回とすると a+2b=X、2a+b=Y。したがってa=(2Y−X)/3、b=(2X−Y)/3が非負整数であることが必要十分。順序の制限が他にないため経路数は二項係数。

## 計算量・制約

時間 $O(\min(a,b)+\log p)$、空間 $O(1)$（固定素数 $p=1000000007$）。
