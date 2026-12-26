---
title: 希望面積との許容差を守って部屋をできるだけ多く割り当てる
documentation_of: ../../daily/algorithm/TolerantApartmentMatches.hpp
---

希望値を持つ人と、実値を持つ部屋がある。差の絶対値が $D$ 以下の人と部屋を一対一に対応させられる。 対応数最大の割当を元の添字対で求める。

## API

`tolerant_apartment_matches(wanted,offered,d)`。値は符号付き64ビット、許容差は非負64ビット。返値の順は希望の昇順。同値も異なる添字。

~~~cpp
#include "daily/algorithm/TolerantApartmentMatches.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::int64_t>a{60,45,80,60},b{30,60,75}; assert(tolerant_apartment_matches(a,b,5).size()==2);
}
~~~

## 正当性と計算量

残っている最小希望と最小部屋を比較する。部屋が小さすぎれば他の希望にも届かない。希望が小さすぎれば他の部屋にも届かない。許容範囲内ならこの二つを組にしてよい。別々に組まれていた二組を交換しても、残り二つの差は許容範囲に収まる。

希望数 $N$・部屋数 $M$ に対し時間 $O(N\log(N+2)+M\log(M+2))$、空間 $O(N+M)$。
