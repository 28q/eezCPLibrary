---
title: 高々 K 項を飛ばすと以降の加算費用が増える最小取得費用
documentation_of: ../../daily/algorithm/DeferredTrapSkippedCosts.hpp
---

列の各位置を通って基礎額に過去のスキップ数を加えた額を払うか、その位置を無料で飛ばす。高々 $K$ 回飛ばせるとき、総支払額を最小化する。

## API

`eez::daily::deferred_trap_skipped_costs(a,k)`

最小額と飛ばす位置の昇順列。同額なら少ないスキップを選ぶ。 $K\ge0$。基礎額は負でもよい。割増は飛ばした位置自身には課されない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/DeferredTrapSkippedCosts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=deferred_trap_skipped_costs({3,1,8},1); assert(p.cost==4 && p.skipped==std::vector<int>{2});
}
~~~

## 成立する理由

$s$ 箇所を飛ばすとき各スキップによる純節約は $a_i-(N-1-i)$。飛ばした組同士の割増が課されない補正 $s(s-1)/2$ は位置によらない。純節約の大きい順に取り、各 $s\le K$ を比較する。

**関連問題：** [CF1684D](https://codeforces.com/contest/1684/problem/D)
