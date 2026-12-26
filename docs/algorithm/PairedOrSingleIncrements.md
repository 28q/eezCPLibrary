---
title: 単独と二人同時の加算を使い最小費用で全値をそろえる
documentation_of: ../../daily/algorithm/PairedOrSingleIncrements.hpp
---

一つの値を 1 増やす費用を $u$、異なる二つの値をそれぞれ 1 増やす費用を $v$ とする。目標値は自由。 全部が同じ値になる最小費用と、省略できない場合がある初期最大値を超えた目標も求める。

## API

`paired_increment_equalization(values,one,two)` は `(cost,target)`。空の場合は `(0,0)`。入力値・費用は非負32ビット、要素数は $2^{32}-1$ 以下。最適費用が64ビット超なら `overflow_error`。

~~~cpp
#include "daily/algorithm/PairedOrSingleIncrements.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{0,3,3}; auto p=paired_increment_equalization(a,10,1); assert(p.first==6 && p.second==6);
}
~~~

## 正当性と計算量

目標 $t$ で総不足を $S$、最大不足を $H$ とする。同時加算を組める最大対数は $\min(\lfloor S/2\rfloor,S-H)$。最大山が余るときは他の全不足とその山を組む。それ以外は最大 2 山から 1 個ずつ取れば、残数 1 以下まで続けられる。$v\ge2u$ のときは単独だけでよい。$v<2u$ で $2H>S$ の領域では費用は $t$ の一次式。均衡領域では $t$ を 2 増やすと偶奇が同じで費用は減らない。従って初期最大値と境界の前後を調べればよい。$N\le2$ は同時加算が差を改善しない。

時間 $O(N)$、追加空間 $O(1)$。
