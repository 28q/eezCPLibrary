---
title: 切断本数上限付き木分割で成分 XOR をすべて一致させる判定
documentation_of: ../../daily/algorithm/EqualXorTreeCutBudget.hpp
---

## 問題

値付き木と K に対し、1 本以上 K−1 本以下の道路を切って全成分の XOR を等しくできるか判定する。

## API

`equal_xor_tree_cut_budget(parent, value, k)`。頂点値は `uint64_t`。木が 1 頂点または $K<2$ なら `false`。

## 計算量

時間・空間ともに $O(N)$。

## なぜ正しいか

全体 XOR が 0 なら任意の 1 カットで等しくなる。非零 $X$ なら成分は奇数個かつ各 XOR は $X$。そのような分割の成分木から葉側に $X$ の塊を二つ順に切れる。下から $X$ が現れたらすぐ取り除いてよい：最適切断をその子孫の同値の塊に取り替えても、残部の XOR は変わらない。二回切れれば残りも $X$。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/EqualXorTreeCutBudget.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(equal_xor_tree_cut_budget({-1,0,1},{7,7,7},3));
}
~~~
{% endraw %}
