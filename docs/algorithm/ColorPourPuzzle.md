---
title: 容量付きスタックの同値接尾辞移送による最短配置変換
documentation_of: ../../daily/algorithm/ColorPourPuzzle.hpp
---

## 問題

同容量の筒の色列と目標配置に対し、最上部の同色層を空か同色の筒へ入るだけ注ぐ最短手順を求める。

## API

`color_pour_puzzle(p,q,capacity,limit=100000)` は最短の注ぎ元・注ぎ先列、不能なら `nullopt`を返す。

筒は底から順、番号付き。筒数・容量は各16以下、状態上限超過は length_error。

## 計算量

S は生成状態数、K は筒数、B は筒数と球数の和。 時間 $O(SK^2B\log(S+1))$、領域 $O(SB)$。

## なぜ正しいか

配置から全合法な一手を列挙し、幅優先順で初めて目標に到達した深さを返す。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ColorPourPuzzle.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto p=color_pour_puzzle({ {0,0},{} },{ {},{0,0} },2); assert(p && p->size()==1);
}
~~~
{% endraw %}
