---
title: 2本の並列スタックで列車を並べ替える
documentation_of: ../../daily/algorithm/DoubleStackRailYard.hpp
---

## 問題

相異なる車両の入庫順 $P$ と出庫順 $Q$ が与えられる。2本のLIFO線への入庫と出庫を交互に行って $Q$ を作れるか求める。

## API

`double_stack_rail_yard(p,q)` は可否・入出庫するスタックと車両の手順を返す。

push=true の操作では source 番目の到着車両を stack（0/1）に入れ、false ではその線の先頭車両を出庫する。本数2は固定で、有効手順の個数は数えない。

車両番号は各列内で相異なること。長さまたは番号集合の不一致は `nullopt`。

## 計算量

$N$ は車両数、$E$ は構成した競合辺の数。 時間 $O(N^2)$、領域 $O(N+E)$。

## なぜ正しいか

出庫順位を a とし、i<j<k で a[k]<a[i]<a[j] のとき i と j を別の線に置く条件を課す。必要性は k が来るまで i を出せないことによる。十分性は各目標を出せる瞬間に出す構成で分かる。まず読み込み、必要車がまだ未到着なら、既読で未出庫の車は全てそれより後の順位である。このとき同じ線で大小が逆になる2台を作ったなら、その未到着の必要車が第3要素になる。従って二部彩色は常に実行できる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/DoubleStackRailYard.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> p{0,1,2}, q{2,0,1};
    auto s=double_stack_rail_yard(p,q); assert(s && s->size()==6);
}
~~~
{% endraw %}
