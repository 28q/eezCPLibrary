---
title: 箱の全品を別箱に移して移動先の色数を答える
documentation_of: ../../daily/algorithm/DestructiveColorBoxUnions.hpp
---

各箱には初め一個ずつ色付きの品がある。操作は箱 $a$ の全商品を箱 $b$ に移し、元の箱を空にする。 各移動直後の移動先の異なる色数を求める。

## API

`DestructiveColorBoxes(colors)`、`move_all(from,to)`、`distinct(box)`。添字0始まり。同じ箱への移動は何もせず現在の色数を返す。

~~~cpp
#include "daily/algorithm/DestructiveColorBoxUnions.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::int64_t> a{4,7,4}; DestructiveColorBoxes b(a); assert(b.move_all(0,1)==2 && b.move_all(1,2)==2 && b.distinct(1)==0);
}
~~~

## 正当性と計算量

色を平衡木で持ち、実物個数が小さい側の集合からもう一方へ挿入する。必要なら入れ物自体を交換して最終結果を移動先へ置く。移される側にいた品は所属する箱の実物個数が少なくとも倍になる。色が重複して消えた節点も含め、挿入は全体で $O(N\log N)$ 回以下。

初期品数 $N$、移動回数 $Q$ に対し全体で $O(N\log^2(N+2)+Q)$ 時間、$O(N)$ 空間。色数の照会は $O(1)$。
