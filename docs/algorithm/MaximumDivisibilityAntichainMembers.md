---
title: 1から2Mの候補集合からM個の非整除集合に参加できる各要素を判定する
documentation_of: ../../daily/algorithm/MaximumDivisibilityAntichainMembers.hpp
---

区間 $[1,2M]$ 内の異なる候補整数が与えられる。どの二要素も一方が他方の倍数でない $M$ 個の集合を、候補から選ぶ。 各元要素について、その要素を含むそのような集合が存在するかを返す。

## API

`maximum_divisibility_antichain_members(m,values)`。$1\le M\le 10^6$。候補は重複不可。集合全体が実現不能なら全件false。

~~~cpp
#include "daily/algorithm/MaximumDivisibilityAntichainMembers.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{1,2,3,4,5}; assert((maximum_divisibility_antichain_members(3,a)==std::vector<bool>{false,true,true,true,true}));
}
~~~

## 正当性と計算量

各整数を奇数 $u$ と $2^e$ の積にすると、各 $u$ の鎖から高々一個で、ちょうど $M$ 個には各鎖から一個ずつ必要。異なる奇数 $u\mid v$ 間では指数に $e_u>e_v$ が必要十分。奇数の降順に子より大きい最小可能指数を、昇順に親より小さい最大可能指数を求める。ある鎖に上下限内の候補指数を固定するには、その全ての真の祖先に最大解、残りに最小解を使えばすべての不等式が成り立つ。

候補数 $N$ に対し時間 $O(N+M\log M)$、空間 $O(N+M)$。
