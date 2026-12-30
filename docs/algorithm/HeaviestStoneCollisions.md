---
title: 最大二要素を差で置換する多重集合の縮約
documentation_of: ../../daily/algorithm/HeaviestStoneCollisions.hpp
---

非負整数の多重集合から最大の二要素を取り除き、差が正ならその差を追加する操作を繰り返す。 最後に残る値を求める。空集合なら 0。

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
