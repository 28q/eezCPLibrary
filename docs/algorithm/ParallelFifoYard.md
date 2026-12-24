---
title: 並列のFIFO引込線で出庫順を組む
documentation_of: ../../daily/algorithm/ParallelFifoYard.hpp
---

## 問題

相異なる番号の車両が列 $P$ の順に到着する。各車両をいずれかのFIFO線路に入れ、列 $Q$ の順に出庫できる最小線路数を求める。

## API

`parallel_fifo_yard(p,q)` は最小線路数と到着順の線路番号を返す。

lane[i] は P[i] を入れる0始まり線路番号。全車両を先に入れてから、希望の番号を該当線の先頭から出すことができる。

車両番号は各列内で相異なること。長さまたは番号集合の不一致は `nullopt`。

## 計算量

$N$ は入力要素数。 時間 $O(N\log N)$、領域 $O(N)$。

## なぜ正しいか

車両を出庫順位に変換すると、同じ線に入る順位は増加する。末尾順位が現在値より小さい線のうち最大の線を延長し、なければ増設する。これは増加部分列被覆の貪欲で、長さが線数に等しい減少部分列が下界を与える。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ParallelFifoYard.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> p{7,1,2}, q{2,7,1};
    auto s=parallel_fifo_yard(p,q); assert(s && s->lanes==2);
}
~~~
{% endraw %}
