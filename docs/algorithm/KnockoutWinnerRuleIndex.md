---
title: 完全二分木の min/max/未指定選択の一点更新と根の可能値数
documentation_of: ../../daily/algorithm/KnockoutWinnerRuleIndex.hpp
---

完全二分木の葉に昇順の番号を割り当てる。各内部節点は左右の子の値の min・max・どちらでも可のいずれかとする。内部節点の条件を一点変更するたびに、根が取り得る値の個数を求める。

## API

`eez::daily::KnockoutWinnerRuleIndex(rules); set(game,rule); count()`

試合を更新し全体の優勝可能人数を返す。 試合番号は初戦の左から順、次の回戦の左から順の 0 始まり。0 は小さい番号・1 は大きい番号・? は未定。参加人数は 2 の冪。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 構築 $O(N)$、更新 $O(\log N)$、照会 $O(1)$、空間 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/KnockoutWinnerRuleIndex.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    KnockoutWinnerRuleIndex p("?0?"); assert(p.count()==3); p.set(2,'1'); assert(p.count()==1);
}
~~~

## 成立する理由

左右の候補選手集合は互いに素で、左の番号は右より小さい。結果が決まっていれば対応する子の人数、未定なら和。更新点から根までだけを再計算する。

**関連問題：** [CF1535D](https://codeforces.com/contest/1535/problem/D)
