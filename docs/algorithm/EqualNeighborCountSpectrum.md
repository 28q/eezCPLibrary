---
title: 在庫を自由に並べたときの隣接一致数が取り得る整数区間を求める
documentation_of: ../../daily/algorithm/EqualNeighborCountSpectrum.hpp
---

記号種ごとの在庫数が与えられ、それら全てを一本の列に自由に並べる。同じ記号が隣接する位置の個数を数える。 実現できる最小値と最大値を返す。両端の間の整数も全て可能である。

## API

`equal_neighbor_count_spectrum(counts)`。各在庫は非負32ビット、総量が64ビットを超えれば例外。空列では[0,0]。

~~~cpp
#include "daily/algorithm/EqualNeighborCountSpectrum.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{5,1,1};auto z=equal_neighbor_count_spectrum(a);assert(z.first==2 && z.second==4);
}
~~~

## 正当性と計算量

隣接一致数は長さから連の数を引いた値。種類別に固めると連数最小、最多種を他種で隔てると連数最大になる。最多種が支配的でなければ隣り合わない列が作れる。最大連数の配分から、連数が複数ある最多種の連数を一つ減らしても、どの種も他の連数+1を超えない。よって種類数までの途中の全連数も実現する。

種類数 $C$ に対し時間 $O(C)$、空間 $O(1)$。
