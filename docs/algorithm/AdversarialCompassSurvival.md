---
title: 方向指定の任意移動を交互に行うゲームの盤内残存保証領域
documentation_of: ../../daily/algorithm/AdversarialCompassSurvival.hpp
---

縦 $H$、横 $W$ の盤で、各手番に攻撃側が指定方向へ押すか見送り、防御側が別の指定方向へ戻すか見送る。途中で盤外に出ないことを防御側が保証できる開始位置を求める。

## API

`adversarial_compass_survival(h,w,attack,defend)`（名前空間 `eez::daily::board`）

方向は `UDLR`、盤の両辺は正、命令列の長さは等しい。返す領域は上下左右すべて半開。`contains(cell)` で判定する。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/AdversarialCompassSurvival.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto r=adversarial_compass_survival(2,3,"R","L"); assert(r.contains({0,1}) && !r.contains({0,2}));
}
~~~
{% endraw %}

## 判定の根拠

安全な長方形から逆算する。防御手は移動前後の和集合を盤内に切り、攻撃手はどちらを選ばれても残る共通部分を取る。どちらも長方形のままで、空集合は以後空。

## 計算量と契約

命令数を $T$ として時間 $O(T)$、追加領域 $O(1)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
