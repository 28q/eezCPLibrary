---
title: 子孫への移動費用が二頂点係数の積となる葉への最小費用
documentation_of: ../../daily/algorithm/AffineDescendantJumpToLeaf.hpp
---

## 問題

根付き木で厳密な子孫へ移動できる。出発駅の係数と到着駅の係数の積を運賃とするとき、各駅から葉までの最小総運賃を求める。

## API

`affine_descendant_jump_to_leaf(parent,a,b)`。係数は符号付き 32 bit。$N\max |a_i|\max |b_i| \le 2^{63}-1$ が必要。入力の全実装範囲を超える場合は `overflow_error`。

## 計算量

時間 $O(N\log^2 N)$、空間 $O(N\log N)$。

## なぜ正しいか

下から処理して既に計算した子孫 $u$ を直線 $b_u x+dp_u$ にする。深さ優先順の部分木区間をセグメント木で切り分け、各区間に登録した直線の $x=a_v$ での最小値を Li Chao 木で得る。葉だけは乗継不要で費用 0。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/AffineDescendantJumpToLeaf.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto [fare,next]=affine_descendant_jump_to_leaf({-1,0,1},{2,10,-1},{7,-7,5});
    assert(fare[0]==10 && next[0]==2);
}
~~~
{% endraw %}
