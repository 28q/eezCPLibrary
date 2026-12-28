---
title: 長方形台の中央へ戻る反射回数から初速と角度を求める
documentation_of: ../../daily/algorithm/CenterReturnBilliards.hpp
---

長方形台の中央から第一象限へ球を送り、指定時間後に中央へ戻す。縦壁・横壁での反射回数を与えて発射角、初速、水平・鉛直速度を求める。

## API

`center_return_billiards(w,h,seconds,vertical,horizontal)`。角での同時反射は両方に数える。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/CenterReturnBilliards.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto z=center_return_billiards(3,4,1,1,1);assert(z.speed==5);
}
~~~
{% endraw %}

## 正当性

反射の度に台を鏡映して展開する。中央の像と元の中央の差は各方向の辺長と反射数の積。この直線変位を経過時間で割ればよい。

## 計算量・制約

時間・空間 $O(1)$。
