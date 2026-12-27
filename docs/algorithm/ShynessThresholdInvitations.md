---
title: 既に立った人数が閾値に達すると立つ観客を全員立たせる最少の招待人数を求める
documentation_of: ../../daily/algorithm/ShynessThresholdInvitations.hpp
---

閾値 $i$ の観客は、既に立った人が $i$ 人以上になった時だけ立つ。各閾値の人数が与えられ、常に最初から立てる補助客を追加できる。 全観客が立つために必要な補助客の最少人数を返す。

## API

`shyness_threshold_invitations(counts)`。ゼロ人数の末尾レベルに届かせる必要はない。

~~~cpp
#include "daily/algorithm/ShynessThresholdInvitations.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint64_t> a{0,2,0,3}; assert(shyness_threshold_invitations(a)==1);
}
~~~

## 正当性と計算量

閾値を小さい順に処理する。人数が正のレベルで先に立った元観客と招待客の合計が閾値に足りなければ、その不足分は後の誰も補えないので追加が必須。ちょうどその分だけ追加すれば今の全員が立つ。累積を列長で飽和させ件数和オーバーフローを避ける。

時間 $O(K)$、空間 $O(1)$。
