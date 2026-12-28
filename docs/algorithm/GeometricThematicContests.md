---
title: 別々の分野を使い、一定倍率で増える日別出題数の総和を最大化する
documentation_of: ../../daily/algorithm/GeometricThematicContests.hpp
---

各分野の問題在庫が与えられる。各開催日は一つの異なる分野だけを使い、翌日の出題数は前日の正確に $g$ 倍。初日の問題数と日数を選べる。 使える最多問題数と、日順の分野・使用個数を返す。

## API

`geometric_thematic_contests(stock,g=2)`。個数は非負32ビット、$g\ge2$。使える分野がなければ空。

~~~cpp
#include "daily/algorithm/GeometricThematicContests.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{3,9,3,1};auto z=geometric_thematic_contests(a);assert(z.total==9);
}
~~~

## 正当性と計算量

日数 $L$ を固定すると、容量が大きい上位 $L$ 分野を小さい方から割り当てればよい。容量 $c_j$ が $xg^j$ 以上である必要十分条件から、最大初日個数は $\min_j\lfloor c_j/g^j\rfloor$。正の解を持つ日数だけ比較して証人を組む。

種類数 $C$、最大在庫 $F$ として時間 $O(C\log C+\log^2(F+2))$、空間 $O(C)$。
