---
title: どの点も隣に同じ高さ以上をもつ補完列を数える
documentation_of: ../../daily/algorithm/NeighborSupportedPeakFillCount.hpp
---

各点が固定値または自由点の列を、0以上 $V$ 未満の値で埋める。すべての点に、自分以上の値を持つ直近の左右いずれかの隣人がいる完成列を数える。

## API

`eez::daily::neighbor_supported_peak_fill_count(a,v,mod)`

指定した正の法での通り数。空列は一通り、一点だけの列は零。 自由点は optional の空値。値域サイズは1から100万まで。法が合成数でもよい。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(NV)$ 時間、$O(V)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/NeighborSupportedPeakFillCount.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(neighbor_supported_peak_fill_count({std::nullopt,std::nullopt},3,100)==3);
}
~~~

## 成立する理由

現在の末尾が左隣に既に支えられたかを区別する。新しい値が大きければ以前の状態に関係なく末尾を支え、自身には右の支えが必要。等しければ両者が支え合い、小さければ元の末尾が既に支えられた場合だけ可能。値域の前後累積でまとめる。

**関連問題：** [CF1067A](https://codeforces.com/contest/1067/problem/A)
