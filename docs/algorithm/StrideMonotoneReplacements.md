---
title: i と i+K の値が非減少になる最小一点置換数
documentation_of: ../../daily/algorithm/StrideMonotoneReplacements.hpp
---

整数列の任意の点を書き換え、すべての $i$ で $a_i\le a_{i+K}$ にする。変更点が最少の完成列を求める。

## API

`eez::daily::stride_monotone_replacements(a,k)`

最少変更数と、変更後の列そのもの。 歩幅は正。入力の負数と重複を許す。$K\ge N$ なら変更不要。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/StrideMonotoneReplacements.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=stride_monotone_replacements({5,4,3,2,1},1); assert(p.changed==4 && p.values.size()==5);
}
~~~

## 成立する理由

位置を歩幅の剰余で分けると独立な列になる。各列で残せる位置は元値の非減少部分列そのもの。最長のものを復元し、それ以外は隣接する保持値で埋めれば下界に達する。

**関連問題：** [LC2111](https://leetcode.com/problems/minimum-operations-to-make-the-array-k-increasing/)
