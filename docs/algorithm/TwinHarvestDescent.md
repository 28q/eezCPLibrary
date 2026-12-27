---
title: 二人が同時に下降する収穫路の最大得点
documentation_of: ../../daily/algorithm/TwinHarvestDescent.hpp
---

二人が指定列から始まり、各行でそれぞれの列を高々1変えて次の行へ降りる。訪れたマスの値を一度ずつ足すとき、最大得点と二人の経路を求める。

## API

`twin_harvest_descent(P,start1,start2,max_states=5000000)`（名前空間 `eez::daily::board`）

盤の値は `int32_t` で負でも可。二人が同じセルなら二重計上しない。`col_pairs` は全行の列対。状態予算超過は `length_error`、解なしを意味しない。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/TwinHarvestDescent.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=twin_harvest_descent({{1,2},{3,4}},0,1); assert(p.sum==10 && p.col_pairs.size()==2);
}
~~~
{% endraw %}

## 判定の根拠

行と二人の列を固定すれば直後の列対は高々9通り。二人が別々に最適化すると重複収穫を表せないので、同じ状態内で当該行の得点を一度だけ加える。後ろ向きDPの最大遷移を復元する。

## 計算量と契約

時間・領域 $O(HW^2)$。評価値自体は二行分だが、復元のため各状態に一バイトを残す。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
