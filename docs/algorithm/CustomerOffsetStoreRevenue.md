---
title: 加算パラメータ付きの閾値×条件成立数の最大化
documentation_of: ../../daily/algorithm/CustomerOffsetStoreRevenue.hpp
---

非負整数列 $B,C$ に対し、各 $C_j$ について $p\cdot|\{i:B_i+C_j\ge p\}|$ が最大となる非負整数 $p$ と、最大値・該当添字数を求める。

関連する一般版: [閾値×条件成立数の最大化](AdditiveReservationPricing.hpp.html)。

## API

`customer_offset_store_revenue(customers,items)`。第1列の長さは20万以下、各値は非負32ビット。第1列が空なら結果は全て0。

~~~cpp
#include "daily/algorithm/CustomerOffsetStoreRevenue.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{2,5},b{2};auto z=customer_offset_store_revenue(a,b);assert(z[0].revenue==8 && z[0].price==4);
}
~~~

## 正当性と計算量

条件成立数が一定の区間では最大の $p$ を取ればよい。$B$ を降順に並べ、成立数を $s$ とすると候補値は $sC_j+sB_{s-1}$（0-indexed）。等値のブロックの末尾だけを候補にする。傾きが増加する整数直線の上包絡を構築し、各 $C_j$ について二分探索する。

列長 $N=|B|, M=|C|$ で時間 $O((N+M)\log(N+2))$、空間 $O(N+M)$。
