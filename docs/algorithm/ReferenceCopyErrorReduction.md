---
title: 共通の参照値から複製して絶対誤差の総和を下げる
documentation_of: ../../daily/algorithm/ReferenceCopyErrorReduction.hpp
---

入力組 $(a_i,b_i)$ と参照値の袋が与えられる。高々 $K$ 個の $a_i$ を袋の値で上書きでき、同じ参照値の複製回数に制限はない。 置換後の絶対差和の最小値と、使う参照値・位置を求める。

## API

`reduce_by_reference_copy(pairs,references,k)` は `error` と `copies`（位置、置換後の値）を返す。32ビット符号付き。初期の絶対差和は64ビット以内。LC1818 では元の $a$ を参照袋に使い、$K=1$。

~~~cpp
#include "daily/algorithm/ReferenceCopyErrorReduction.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::int32_t,std::int32_t>> a{ {1,2},{7,3},{5,5} }; std::vector<std::int32_t> r{1,7,5};
    auto p=reduce_by_reference_copy(a,r,1); assert(p.error==3 && p.copies.size()==1);
}
~~~

## 正当性と計算量

各位置での最良の参照値は、整列した参照袋で目標値をはさむ二つのいずれか。複製回数に制限がないため位置同士は干渉せず、得られる正の改善量の大きい順に高々 $K$ 個を選ぶのが最適。

位置数 $N$・参照数 $M$ として時間 $O(M\log M+N\log(M+2)+N\log N)$、空間 $O(N+M)$。
