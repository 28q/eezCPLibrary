---
title: 同色を重ねず大きさが増えるグループを作る
documentation_of: ../../daily/algorithm/IncreasingColorGroups.hpp
---

色別上限が与えられる。各グループは同色を 2 回使わず、グループの大きさは正で狭義増加とする。余りは捨ててよい。 作れるグループ数の最大値を求める。

## API

名前空間は `eez::daily`。`maximum_increasing_color_groups(limits)`。色ごとに指定した上限まで使用可能。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/IncreasingColorGroups.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(maximum_increasing_color_groups(A{1,2,5})==3);
}
~~~

## 正当性と計算量

グループ数 $g$ を固定すると、大きさを $1,2,\ldots,g$ に削れる。各色から各グループに 1 本の容量 1 の辺を張る二部流を考える。任意の $r$ グループが消費できる色個数は高々 $\sum_i\min(c_i,r)$。最大流最小カット定理より、全グループ部分集合について需要の和がこの容量以下なら十分。大きい $r$ 組の和 $r(2g-r+1)/2$ だけを各 $r$ で照合すればよい。ソート後に色上限の総和を掃き、$g$ を二分探索する。

色数 $D$ として時間 $O(D\log D)$、追加空間 $O(D)$。
