---
title: 右・下への任意長ジャンプを一回以上行う最大差益を求める
documentation_of: ../../daily/algorithm/SouthEastJumpGain.hpp
---

各セルに値がある。同行の右方または同列の下方へ任意長移動し、移動ごとに到達値−出発値を得る。少なくとも一回移動する経路の最大合計を求める。

## API

`south_east_jump_gain(matrix)`。最大が負でも空経路を選ばない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SouthEastJumpGain.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Matrix a; a.emplace_back(std::initializer_list<int>{5,2});auto z=south_east_jump_gain(a); assert(z && z->gain==-3);
}
~~~
{% endraw %}

## 正当性

各手の差は始終点差に望遠和する。終点の左上にある自身以外の最小値を知ればよい。直上と直左までの矩形最小を合わせ、その後に自身を含めて次へ渡す。

## 計算量・制約

時間 $O(HW)$、追加空間 $O(W)$。
