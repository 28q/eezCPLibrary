---
title: 毎回いちばん重い二石を衝突させる
documentation_of: ../../daily/algorithm/HeaviestStoneCollisions.hpp
---

石の重さの多重集合に対し、毎回最も重い二石を取り除く。差が正ならその重さの石を戻す。 最後に残る重さ（なければ 0）を求める。

## API

`heaviest_collision_remainder(stones)` は非負32ビットの重さを返す。空・全消滅なら 0。任意の組を選んで最小化する `LastStoneDiscrepancy.hpp` とは異なる。

~~~cpp
#include "daily/algorithm/HeaviestStoneCollisions.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{2,7,4,1,8,1};
    assert(heaviest_collision_remainder(a)==1);
}
~~~

## 正当性と計算量

最大ヒープから二度取り出した重さは、規則の選ぶ二石と等しい。同じ重さの石の選び方は多重集合の更新結果を変えない。差のみを戻して同じ操作を繰り返す。

石数 $N$ に対して時間 $O(N\log N)$、追加空間 $O(N)$。
