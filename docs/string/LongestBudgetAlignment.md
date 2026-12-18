---
title: 不一致費用が上限以内の最長対応区間
documentation_of: ../../daily/string/LongestBudgetAlignment.hpp
---

## 問題

2つの列と、各位置の組に対する非負の費用が与えられる。それぞれの列から同じ長さの連続区間を選び、順に対応させた費用の総和が上限以下となる最長の区間対を求める。

## API

- `longest_budget_alignment(n,m,budget,score)`：長さ $N,M$ と上限を渡す。 `score(i,j)` は位置の組の非負の標準整数（64ビットまで）を返す純粋な関数。同じ組を窓の追加・削除で再評価するので、毎回同じ費用が必要。挿入や削除は行わない。
- `longest_mismatch_alignment(a,b,budget)`：一致を費用0、不一致を費用1とする。列は `size()` と添字アクセスを備える。
- `first,second,length,cost` は各区間の開始位置、共通の長さと実際の費用。開始位置は0始まり。同じ長さなら費用では比較せず、開始位置の組の辞書順を使う。非空の候補がなければすべて0。
- 上限と費用は符号なし64ビットに収まること。個別の費用の負値は `std::invalid_argument`。追加前に窓の和を `budget - score` と比較するため、和が型の上限を超える場合も桁あふれさせず処理する。単独の費用が上限を超える位置では窓をリセットする。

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

長さ $N,M$ とし、費用関数を定数時間とすると、時間 $O(NM)$、追加領域 $O(1)$。各対応位置のコールバック呼び出しは高々2回。空の列があれば呼び出しなしで定数時間。

開始位置の差が同じ対応を一つの対角線として、非負費用の窓を2本の添字で伸縮させる。
