---
title: 工程間待機不可・順序固定のフローショップ最短完了時刻
documentation_of: ../../daily/algorithm/NoWaitBrewingLineStarts.hpp
---

## 問題

工程能率と製品ごとの係数の積を処理時間とし、同じ順に製品を全工程へ流す。各製品が工程間で待機できないときの最短完了時刻と投入時刻列を求める。

## API

`no_wait_brewing_line_starts(skill, weight)` は `{finish, starts}`。所要時間は `skill[i]*weight[j]`。両列の要素は非負の `uint32_t`。製品があれば工程は 1 個以上。合計の表現超過は例外。

## 計算量

$M$ 製品・$N$ 工程に対し時間 $O(NM+N+M)$、空間 $O(N+M)$。

## なぜ正しいか

製品の投入時刻を固定すると待機なしのため各工程の開始はそこまでの処理時間和だけずれる。直前の製品の終了より前に始めてはならない制約を、全工程について投入時刻へ換算する。その最大値が最早投入であり、遅延は後続製品の制約を改善しない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/NoWaitBrewingLineStarts.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto r=no_wait_brewing_line_starts({1,1,1},{1,1,1});
    assert(r.finish==5 && r.starts.back()==2);
}
~~~
{% endraw %}
