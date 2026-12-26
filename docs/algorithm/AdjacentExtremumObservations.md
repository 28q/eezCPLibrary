---
title: 隣接対の最小値・最大値が混在する観測から列を構成する
documentation_of: ../../daily/algorithm/AdjacentExtremumObservations.hpp
---

各隣接対について、その最小値または最大値が一つ与えられる。点ごとの許容範囲内で観測をすべて満たす列を求める。

## API

`eez::daily::adjacent_extremum_preimage(obs,lo,hi)`

条件を満たす整数列。不能なら `nullopt`。 観測 `{value, maximum}` のフラグが `true` なら最大、`false` なら最小。閉区間 `[lo[i],hi[i]]`。長さ不正は `invalid_argument`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/AdjacentExtremumObservations.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto x=adjacent_extremum_preimage({ {2,false},{7,true} },{0,0,0},{9,9,9});
    assert(x && std::min((*x)[0],(*x)[1])==2 && std::max((*x)[1],(*x)[2])==7);
}
~~~

## 成立する理由

最小値の観測は両端の下限、最大値の観測は両端の上限を与える。それだけでなく、どちらか一端が観測値と等しくなければならない。辺ごとにその担当端点を選ぶ2状態DPを行う。連続する辺が同じ点を担当させるときだけ、指定値の一致を調べれば十分。未指定の点には下限を入れられる。
