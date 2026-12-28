---
title: 作者ごとの三難度在庫から、二部門セットを最大で何組作れるか求める
documentation_of: ../../daily/algorithm/TwinDivisionAuthorKits.hpp
---

上位部門用に同一作者の難・中を一個ずつ、下位部門用に同一作者の中・易を一個ずつ消費する。二部門間の作者は異なってよい。 両部門が一つずつそろう開催回数の最大値を返す。

## API

`twin_division_author_kits(stock)`。各組は(難,中,易)の32ビット非負数、作者数100万以下。

~~~cpp
#include "daily/algorithm/TwinDivisionAuthorKits.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::array<std::uint32_t,3>> a{ {3,2,0},{0,2,2} };assert(twin_division_author_kits(a)==2);
}
~~~

## 正当性と計算量

作者ごとに中級数だけの容量を持ち、二部門へ難数・易数だけ流せる二口のフローとなる。両需要を各 $k$ 満たすのに必要なカットは、上位単独・下位単独・両部門の三条件。各作者での容量は順に $\min(H,M),\min(E,M),\min(H+E,M)$。整数フローなので十分でもある。

時間 $O(N)$、空間 $O(1)$。
