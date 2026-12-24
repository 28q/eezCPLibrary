---
title: 全ての円環窓の和を単位編集で等しくする
documentation_of: ../../daily/algorithm/EqualCyclicWindowSumEdits.hpp
---

円環列の一点を 1 増減し、長さ K の全ての円環窓の和が一致するようにする。 最小単位手数と完成列。

## API

`eez::daily::equal_cyclic_window_sum_edits(p,k)`

1≤K≤N。範囲外は std::nullopt。負の値を含む列にも対応。N≤INT_MAX。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/EqualCyclicWindowSumEdits.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{1,4,1,3};
    auto a=equal_cyclic_window_sum_edits(p,2);
    assert(a && a->unit_edits==1);
}
~~~

## 成立する理由

隣り合う窓和の差が 0 である条件は、入る点と出る点の値が等しいこと。その全体は添字の差 K をたどった閉路ごとの等値条件、つまり $\gcd(N,K)$ 個の剰余類となる。各群の絶対差和を最小にする中央値に全点を動かせばよい。
