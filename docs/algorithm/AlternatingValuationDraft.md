---
title: 要素選択ゲーム（二人の評価値が異なる場合の最適得点差）
documentation_of: ../../daily/algorithm/AlternatingValuationDraft.hpp
---

各品につける二人の評価額が与えられる。交互に残る一品を選び、自分の評価額を得る。どちらも最終得点差を自分に有利にする。 先手得点から後手得点を引いた最適差と最適な取り順を求める。

## API

`alternating_valuation_draft(items)`。各 `DraftValuations{first,second}` は非負32ビット。返り値 `score_difference,order` の添字は0始まり。品数は32ビット範囲、同点順は任意。

~~~cpp
#include "daily/algorithm/AlternatingValuationDraft.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<DraftValuations> v{ {8,10}, {5,1}, {1,2} };
    auto p=alternating_valuation_draft(v);
    assert(p.order.front()==0 && p.score_difference==8);
}
~~~

## 正当性と計算量

先手が取った集合を $A$ とすると差は $-\sum_i b_i+\sum_{i\in A}(a_i+b_i)$。二人の目標はこの共通優先値の総和を多く先手へ配ることと少なく配ることに置き換わる。どの手番でも最大の残り値を取って損しない。たとえば大きい品を相手に先取させる選択は、両者の取得の入替えで改善できる。

品数 $N$ に対して時間 $O(N\log N)$、追加空間 $O(N)$。
