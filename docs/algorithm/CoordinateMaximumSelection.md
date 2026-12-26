---
title: 座標最大だけで目標ベクトルを組み立てる
documentation_of: ../../daily/algorithm/CoordinateMaximumSelection.hpp
---

同じ次元の整数ベクトルの袋が与えられる。空でない部分集合を選び、各座標で選んだ値の最大値を取る。 結果が指定ベクトルと一致する選択を返すか、不可能と判定する。

## API

`coordinate_maximum_selection(candidates,target)` は元添字列か `nullopt`。最小個数は保証しない。次元 0 では候補が 1 本あれば成功。異なる次元は不正。

~~~cpp
#include "daily/algorithm/CoordinateMaximumSelection.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::vector<std::int32_t>> a{ {2,5,3},{1,8,4},{1,7,5} };
    std::vector<std::int32_t> t{2,7,5}; auto p=coordinate_maximum_selection(a,t); assert(p && p->size()==2);
}
~~~

## 正当性と計算量

目標を一座標でも超す候補は選べない。残りが各座標で少なくとも一度目標値を達成することが必要十分。未達の座標を達成したベクトルだけを残せば、明示的な証人も得る。

候補数 $N$・次元 $D$ に対し時間 $O(ND+N+D)$、出力込み空間 $O(D+1)$。
