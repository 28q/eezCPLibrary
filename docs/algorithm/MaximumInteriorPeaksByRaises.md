---
title: 単位加算で局所最大数を最大化する最小総加算量
documentation_of: ../../daily/algorithm/MaximumInteriorPeaksByRaises.hpp
---

整数列の任意の位置に1ずつ足せる。両隣より高い内点の個数を最大化し、その中で総加算量が最少となる山と追加量を求める。

## API

`eez::daily::maximum_interior_peaks_by_raises(a)`

cost、山の添字 peaks、対応する加算量 raises。両端は数えない。負値も許す。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/MaximumInteriorPeaksByRaises.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(maximum_interior_peaks_by_raises({5,2,1,4,3}).cost==4);
}
~~~

## 成立する理由

隣り合う二点はともに山にできず、選んだ山に必要な加算量は元の両隣だけで決まる。個数最大、次に費用最小の二基準でパス上の非隣接選択を解けばよい。

**関連問題：** [LC3891](https://leetcode.com/problems/minimum-increase-to-maximize-special-indices/)
