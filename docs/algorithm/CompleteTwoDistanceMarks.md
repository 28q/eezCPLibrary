---
title: 定規に二種類の測れる距離を最少の印で追加する
documentation_of: ../../daily/algorithm/CompleteTwoDistanceMarks.hpp
---

整数定規 $[0,L]$ に両端を含む印がある。二つの指定距離それぞれについて、その距離だけ離れた印の対が存在するように印を足す。 追加印が最少となる位置の列を返す。

## API

`complete_two_distance_marks(marks,l,dx,dy)`。両距離は1..L、元の印は0..Lで両端必須、重複可。空の解は既に両距離が測れることを示す。

~~~cpp
#include "daily/algorithm/CompleteTwoDistanceMarks.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{0,10}; auto r=complete_two_distance_marks(a,10,3,7); assert(r.size()==1 && (r[0]==3 || r[0]==7));
}
~~~

## 正当性と計算量

一距離 $d$ だけ足りないなら、両端の0が既存なので位置 $d$ に印を足せば足りる。両方足りず一個の新しい印で達成するには、それぞれの対に同じ新規印が属する必要がある。そこで既存値の $\pm d_x$ を列挙して $d_y$ の相手があるか調べる。見つからなければ $d_x,d_y$ 二印が最適。

相異なる印数 $D$ に対して時間 $O(N\log(D+2))$、空間 $O(D)$。
