---
title: 前方だけを訪れ偶奇を切り替えるたび課金される最高得点
documentation_of: ../../daily/algorithm/ParityChangeVisitPlan.hpp
---

整数列の先頭から始め、その後は大きな添字へ好きに飛べる。訪問点の値を得るが、直前と偶奇が異なる移動には固定の費用がかかる。最高得点の道順を求める。

## API

`eez::daily::parity_change_visit_plan(a,toll)`

到達できる最大得点と、飛び先を含む訪問添字列。 費用は非負の int。各値は任意の int。空入力では得点零。非空なら先頭訪問は必須。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/ParityChangeVisitPlan.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=parity_change_visit_plan({2,3,6,1,9,2},5); assert(p.score==13);
}
~~~

## 成立する理由

最後に訪れた値の偶奇の二状態だけを記憶する。各点で同じ偶奇の最良値、または逆の偶奇の最良値から費用を引いたもののうち、大きい方を親にする。いつでも訪問を打ち切れる。

**関連問題：** [LC2786](https://leetcode.com/problems/visit-array-positions-to-maximize-score/)
