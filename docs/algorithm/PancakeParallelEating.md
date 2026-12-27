---
title: 全皿の一斉消費と一皿だけの分割を使って全てを最短時間で食べる
documentation_of: ../../daily/algorithm/PancakeParallelEating.hpp
---

一分ごとに、全員が自分の皿から一枚ずつ食べるか、誰も食べず一つの皿を二皿へ分けるかを選ぶ。新しい人の皿を使える。 空になる最短時間と、その一例で使う分割回数・消費回数を返す。

## API

`pancake_parallel_eating(piles)`。一皿100万枚以下、皿数32ビット以下、空皿も可。`minutes,splits,eating` を返す。

~~~cpp
#include "daily/algorithm/PancakeParallelEating.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{9}; auto v=pancake_parallel_eating(a); assert(v.minutes==5 && v.eating==3);
}
~~~

## 正当性と計算量

消費回数を $m$ と決める。初期の皿 $x$ に由来する最終の皿が $t$ 枚なら、各消費分でその系統から食べられる量は高々 $t$。よって $t\ge\lceil x/m\rceil$、必要な分割回数は $\lfloor(x-1)/m\rfloor$。最初にその通り分割すれば達成する。各候補 $m$ で $m,2m,\ldots$ より大きい皿の数を足すと全分割数が得られる。

最大枚数 $V$ として時間 $O(N+V\log(V+2))$、空間 $O(V)$。
