---
title: ちょうど指定行数を担当者に配り、誤り総数が上限内となる配分数を求める
documentation_of: ../../daily/algorithm/BugBudgetLineAllocation.hpp
---

担当者 $i$ が書く一行には必ず $a_i$ 個の誤りがある。担当者ごとの非負の行数を選び、総行数を指定値に合わせる。 誤りが上限以下となる異なる担当行数ベクトルの個数を指定法で返す。行の並び順は区別しない。

## API

`bug_budget_line_allocation(bugs,lines,cap,mod)`。担当者・行数・上限は各500以下、法は正32ビット。誤り0の担当者も許す。

~~~cpp
#include "daily/algorithm/BugBudgetLineAllocation.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<unsigned>a{1,1,1}; assert(bug_budget_line_allocation(a,3,3,100)==10);
}
~~~

## 正当性と計算量

担当者を一人ずつ加え、行数・正確な誤り数を添字にしたDPを更新。行数を昇順にすれば、新担当者を既に用いた状態へもう一行足せる。こうして同じ行数ベクトルを順列として重ねて数えない。

担当者数 $N$、行数 $L$、誤り上限 $B$ として時間 $O(NL(B+1)+B)$、空間 $O((L+1)(B+1))$。
