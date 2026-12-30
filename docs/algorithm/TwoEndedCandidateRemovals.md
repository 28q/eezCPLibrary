---
title: 現在の両端 C 個から最小要素を K 回削除した順序
documentation_of: ../../daily/algorithm/TwoEndedCandidateRemovals.hpp
---

毎回、残った列の先頭または末尾 C 個に含まれる最小値を削除する。同値なら元の添字の小さい方を選び、K 回の削除順を求める。

## API

`eez::daily::two_ended_candidate_removals(a,k,c)`

支払総額 `total` と元添字の列 `order`。 $C>0,\ 0\le K\le N$。不正なら `invalid_argument`。候補が重なる場合も二重には入れない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $M=\min(C,N)$ として $O((M+K)\log M)$（$M\le1$ は $O(M+K)$） 時間・$O(M+K)$ 空間（出力込）。

## 使用例

~~~cpp
#include "daily/algorithm/TwoEndedCandidateRemovals.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto x=two_ended_candidate_removals({8,1,5,2,9},3,2);
    assert(x.total==8 && x.order==std::vector<int>({1,3,2}));
}
~~~

## 成立する理由

左から入った候補と右から入った候補を別のヒープに入れる。二つの先頭の小さい方が全候補の最小。補充は取り出した側だけでよく、二つのポインタが出会えば未登録の要素はない。キーを価格と元位置の対にすることで同額時の規則も保つ。

**関連問題：** [LC2462](https://leetcode.com/problems/total-cost-to-hire-k-workers/)
