---
title: 根から葉への交互選択ゲームのパス中央値 minimax
documentation_of: ../../daily/algorithm/AlternatingTreePathMedianGame.hpp
---

## 問題

整数付き根付き木で、二人が交互に子への移動を選ぶ。葉に着いた時の道上の中央値を先手は最大化、後手は最小化するときの値を求める。

## API

`alternating_tree_path_median_game(parent, value)`。先手は根から最初の子を選ぶ。負値を含む `int32_t` にも対応。

## 計算量

時間 $O(N\log N)$、空間 $O(N)$。

## なぜ正しいか

根から現在頂点までだけを頻度木に登録し、DFS の入退出で更新すると、各葉の道の中央順位を取得できる。ゲーム木の終端値が決まれば、偶数深さは最大・奇数深さは最小を子から伝播するだけである。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/AlternatingTreePathMedianGame.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(alternating_tree_path_median_game({-1,0,0},{1,4,7})==4);
}
~~~
{% endraw %}
