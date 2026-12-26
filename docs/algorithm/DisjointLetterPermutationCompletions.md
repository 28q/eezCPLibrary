---
title: 各行各列にAとBを1個ずつ置く部分盤の補完数
documentation_of: ../../daily/algorithm/DisjointLetterPermutationCompletions.hpp
---

正方形盤に A,B の一部が固定されている。各セルには高々一文字とし、全ての行と列に A,B がそれぞれ1個ずつある最終盤の個数を法10^9+7で求める。

## API

`disjoint_letter_permutation_completions(g)`。文字は .,A,B。N≤2000。点数や最適配置ではなく補完数を求める。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/DisjointLetterPermutationCompletions.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(disjoint_letter_permutation_completions({"..",".."})==2);
}
~~~
{% endraw %}

## 正当性

A,B 各々では未使用行・列の全単射を埋める。新しいAとBが同じセルを使う事象を包除する。衝突 k 個は、両文字とも未使用の行・列から k 個ずつ選び対にするので、選び方は二項係数2個と k! の積。その行・列には固定文字はないため、残りのA補完における固定Bセルの禁止位置数は k に依存しない。禁止位置は異なる行・列に1つずつなので、その禁止も二項包除で数えられる。B側も同様。

## 計算量・制約

時間 $O(N^2)$、領域 $O(N)$（入力を除く）。
