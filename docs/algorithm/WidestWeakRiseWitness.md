---
title: 値が下がらない最も離れた二位置を復元する
documentation_of: ../../daily/algorithm/WidestWeakRiseWitness.hpp
---

整数列に対し $i<j$ かつ $A_i\le A_j$ を満たす二位置のうち、添字差 $j-i$ が最大の組を求める。

## API

`eez::daily::widest_weak_rise_witness(a)`

解があれば (i,j)、なければ nullopt。 負値と同値を許す。最大幅0の自己対は返さない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/WidestWeakRiseWitness.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=widest_weak_rise_witness({6,0,8,2,1,5}); assert(p && p->second-p->first==4);
}
~~~

## 成立する理由

左候補は過去の最小値を狭義に更新する位置だけで十分。右から見ると成立した左候補に対して今の右端が最遠なので、候補を一度ずつ取り除ける。

**関連問題：** [LC962](https://leetcode.com/problems/maximum-width-ramp/)
