---
title: 二候補の和を一点挿入して最大隙間を縮める
documentation_of: ../../daily/algorithm/PairSumGapInsertion.hpp
---

昇順列 P に、候補集合 D,F の各一点を足した値を高々一つ挿入し、隣接差の最大を最小にする。 達成する最大差と、役立つ場合の挿入値。

## API

`eez::daily::pair_sum_gap_insertion(p,d,f)`

P は非減少、候補は int、挿入値は 64 ビット。入れる位置は元の全範囲内。長さ 0,1 または改善不能なら挿入しない。非整列なら std::nullopt。

**計算量：** 集合サイズを $D,F$ として $O(N+(D+F)\log(F+2))$ 時間、$O(F)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/PairSumGapInsertion.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{0,10,12},d{2,3},f{3};
    auto a=pair_sum_gap_insertion(p,d,f);
    assert(a && a->largest_gap==5 && a->inserted==5);
}
~~~

## 成立する理由

最大隙間が複数あれば一度の挿入では最大値は変わらない。一つだけなら中点に最も近い候補和を探せば、分割後の長い側を最小にできる。D の各要素ごとに F を二分探索し、中点の近傍だけを検査。得られた長さと元の二番目の隙間の大きい方が答え。
