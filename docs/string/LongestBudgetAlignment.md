---
title: 不一致費用が上限以内の最長対応区間
documentation_of: ../../daily/string/LongestBudgetAlignment.hpp
---

## 問題

2つの列と、各位置の組に対する非負の費用が与えられる。それぞれの列から同じ長さの連続区間を選び、順に対応させた費用の総和が上限以下となる最長の区間対を求める。

## API

- `longest_budget_alignment(n,m,budget,score)`：長さ $N,M$ と上限を渡す。 `score(i,j)` は位置の組の非負整数費用を返す純粋な関数。挿入や削除は行わない。
- `longest_mismatch_alignment(a,b,budget)`：一致を費用0、不一致を費用1とする。列は `size()` と添字アクセスを備える。
- `first,second,length,cost` は各区間の開始位置、共通の長さと実際の費用。同じ長さなら開始位置の組が辞書順最小。非空の候補がなければすべて0。
- 上限と費用は符号なし64ビットに収まること。個別の費用の負値は例外。判定の途中で費用総和が符号なし64ビットを超えても、上限を超えた窓として扱う。

~~~cpp
#include "daily/string/LongestBudgetAlignment.hpp"
#include <cassert>
#include <string_view>
int main() {
    using namespace std::literals;
    const auto p=eez::daily::longest_mismatch_alignment("xabxy"sv,"qabzyu"sv,1);
    assert(p.first==1 && p.second==1 && p.length==4 && p.cost==1);
}
~~~

## 計算量

長さ $N,M$ とし、費用関数を定数時間とすると、時間 $O(NM)$、追加領域 $O(1)$。空の列があれば定数時間。

開始位置の差が同じ対応を一つの対角線として、非負費用の窓を2本の添字で伸縮させる。
