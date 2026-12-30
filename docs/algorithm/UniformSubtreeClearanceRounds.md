---
title: 残存頂点を一様に選んで部分木を削除する全削除の期待操作数
documentation_of: ../../daily/algorithm/UniformSubtreeClearanceRounds.hpp
---

## 問題

残る駅を一様に一つ選び、その駅以下を全部取り除く。全駅を取り除くまでの操作回数の期待値を求める。

## API

`expected(parent)`。根だけ −1 の親配列から長倍精度で返す。

## 計算量

時間・空間 $O(N)$。

## なぜ正しいか

ランダム順列を走査し、まだ消されていない駅だけを選ぶと同じ分布になる。ある駅が明示的に選ばれるのは自身と祖先のうちで最初に現れた場合だけなので、確率は $1/(\mathrm{depth}+1)$。線形性で和を取る。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/UniformSubtreeClearanceRounds.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(UniformSubtreeClearanceRounds::expected({-1,0,0})==2);
}
~~~
{% endraw %}
