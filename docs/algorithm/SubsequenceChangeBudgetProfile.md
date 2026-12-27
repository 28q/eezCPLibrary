---
title: 値が切り替わる回数を制限した最長部分列を求める
documentation_of: ../../daily/algorithm/SubsequenceChangeBudgetProfile.hpp
---

整数列から添字の順に選ぶ。隣接して選んだ値が異なる箇所を高々 $j$ 個にしたときの最長長を、$j=0,\ldots,K$ ごとに求める。

## API

`eez::daily::subsequence_change_budget_profile(values,k)`

全予算の最適長を一つの DP で返す。 $0\le K\le N$。同じ値は切替にならない。空列の長さは 0。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 相異値数を $D$ として $O(N(\log(D+1)+K+1))$ 時間、$O((D+1)(K+1))$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/SubsequenceChangeBudgetProfile.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=subsequence_change_budget_profile({1,2,1,1,3},2); assert(q.back()==4);
}
~~~

## 成立する理由

末尾の値・切替予算ごとに長さを保持する。同値の末尾へはそのまま追加でき、予算を一つ消費すれば別の値の全体最良から追加できる。直前も同値の場合は消費しなくても有効なので上限付きの最適値を損なわない。

**関連問題：** [LC3177](https://leetcode.com/problems/find-the-maximum-length-of-a-good-subsequence-ii/)
