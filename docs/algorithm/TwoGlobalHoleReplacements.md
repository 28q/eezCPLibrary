---
title: 二つの共通置換値で欠損列の最大隣接差を最小化する
documentation_of: ../../daily/algorithm/TwoGlobalHoleReplacements.hpp
---

正整数と欠損 −1 の列に対し、全体で二つの正整数を選び、各欠損をどちらかで埋める。隣接差の絶対値の最大を最小化し、置換後の列を返す。

## API

`eez::daily::two_global_hole_replacements(a)`

difference は最適最大差、values は完成列、low と high は共通置換値。 −1 以外は正整数。長さ0・1の最大差は0とする。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $V$ を既知値の幅として $O(N\log(V+2))$ 時間、出力を含め $O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/TwoGlobalHoleReplacements.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto r=two_global_hole_replacements({1,-1,5}); assert(r.difference==2 && r.values[1]==3);
}
~~~

## 成立する理由

欠損に接する既知値の最小・最大を m,M とする。差上限 D で存在する二値は、各端に対応する m+D と M−D へ内側に寄せても被覆を失わない。区間が重なるなら一値で足りる。各欠損ランは同一値で両端に接するか、二値が近く長さ2以上なら途中で切り替えられる。

**関連問題：** [LC3357](https://leetcode.com/problems/minimize-the-maximum-adjacent-element-difference/)
