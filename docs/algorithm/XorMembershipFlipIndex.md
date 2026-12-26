---
title: 区間反転する所属マスクごとに各組のXORを答える
documentation_of: ../../daily/algorithm/XorMembershipFlipIndex.hpp
---

値が固定の列で各点が二組の片方に属する。半開区間内の全点の所属を逆転し、各組の値の XOR を随時答える。

## API

`eez::daily::XorMembershipFlipIndex(a, group); flip(l,r); value(group)`

区間反転と各組の XOR の定数時間問い合わせ。 値は `uint32_t`。所属長の違いは `invalid_argument`、添字範囲違反は `out_of_range`。空の組の XOR は 0。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 構築時間・領域 $O(N)$、更新・問い合わせともに $O(1)$。

## 使用例

~~~cpp
#include "daily/algorithm/XorMembershipFlipIndex.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    XorMembershipFlipIndex p({1,2,4},{false,false,true}); p.flip(1,3); assert(p.value(false)==5 && p.value(true)==2);
}
~~~

## 成立する理由

反転区間にある値は必ず片方の組から離れ他方に入る。元の所属と関係なく、各組の XOR に区間全体の XOR を掛け合わせれば更新できる。値列は不変なので区間 XOR 自体が接頭 XOR 二回の参照で得られる。

**関連問題：** [CF1872E](https://codeforces.com/problemset/problem/1872/E)
