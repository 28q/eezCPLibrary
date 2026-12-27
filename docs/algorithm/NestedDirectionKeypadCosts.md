---
title: 固定の方向キー盤を多段につないだときの最少押下数を求める
documentation_of: ../../daily/algorithm/NestedDirectionKeypadCosts.hpp
---

下段の数値盤を0個以上の方向キー盤を経由して操作し、与えた既知の数字列とAを入力する。方向は移動、Aは現在キーの押下で、穴へは進めない。最上段の人によるボタン押下数の最小を求める。

## API

`NestedDirectionKeypadCosts(layers)` で0〜25段を前計算し、`presses(known_digits_and_A)`。全カーソルはAから開始。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/NestedDirectionKeypadCosts.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    NestedDirectionKeypadCosts p(2); assert(p.presses("029A")==68);
}
~~~
{% endraw %}

## 正当性

あるキーを押し終えると直接上の盤はAに戻る。上段を一つ動かし押すコスト表が分かれば、現在の盤上位置と上段の直前の押下キーの対でDijkstraし、任意の有効な移動列と最後のAを最小化できる。これを人の単位押下から数値盤まで積み上げる。幾何学的な最短移動だけに限定しない。

## 計算量・制約

二種の盤サイズは固定。段数 $L$ の前計算は $O(L+1)$、以後は入力長 $N$ ごとに $O(N)$。状態表の空間は $O(1)$。
