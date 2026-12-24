---
title: 両端の値が等しい区間をまとめて削除する
documentation_of: ../../daily/algorithm/EqualEndpointBlockErasure.hpp
---

両端の値が等しい非空区間を削除する操作で、指定された順序の列 Q を残す。 最少回の削除区間（元添字の半開区間）。

## API

`eez::daily::equal_endpoint_block_erasure(p,q,budget)`

一点だけも削除可。不可能なら `std::nullopt`。N<INT_MAX、既定 800 万表セルを超えれば `std::length_error`。

**計算量：** $O((M+1)N\log(N+2))$ 時間、$O((M+1)(N+1))$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/EqualEndpointBlockErasure.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{3,8,3,5},q{5};
    auto a=equal_endpoint_block_erasure(p,q);
    assert(a && a->size()==1 && a->front().second==3);
}
~~~

## 成立する理由

最終的に残さない点について、各削除操作の両端の元添字を結ぶと、それらの区間は交差せず、入れ子か互いに素になる。内側の先行削除は、両端が等しい外側の削除で最初から丸ごと取り除ける。従って最適解を、残す一点と、両端が等しい互いに交わらない削除区間の分割として探せる。Q の接頭辞を残す P の接頭辞 DP で、終端と同じ値を持つ全始点の前の最小値を辞書に貯める。
