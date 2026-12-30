---
title: 複数スタックへの逐次挿入と昇順削除が可能な最長接頭辞
documentation_of: ../../daily/algorithm/StackWashableArrivalPrefix.hpp
---

## 問題

食器を到着順に既存の山または一番右の新しい山に積み、左端の山からだけ回収する。昇順回収できる最長接頭辞を求める。

## API

`stack_washable_prefix(labels)`。相異なる `int64_t` の食器番号を到着順に渡す。同じ番号を二度与えた場合は `invalid_argument`。

## 計算量

時間 $O(N\log N)$、空間 $O(N)$。

## なぜ正しいか

左の山をすべて回収するまで右の山は使えないので、左の山の番号は右より小さく、各山では上ほど小さい必要がある。新着の置場は底が新着より大きい最左の山（なければ右端に新設）。その山で新着より小さい頂部を先に取り出すことは強制で、さらに左の山はそれらより小さい。強制回収済みの最大値より小さな新着が来た時点で初めて不可能になる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/StackWashableArrivalPrefix.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::int64_t>a{4,5,2,3,1};assert(stack_washable_prefix(a)==4);
}
~~~
{% endraw %}
